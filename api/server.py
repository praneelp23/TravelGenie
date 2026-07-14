import http.server
import socketserver
import json
import subprocess
import os
import sys
import urllib.parse

PORT = 5000
WEB_DIR = "web"
EXECUTABLE = "TravelGenie.exe" if sys.platform.startswith("win") else "./TravelGenie"

class TravelGenieHandler(http.server.SimpleHTTPRequestHandler):
    def translate_path(self, path):
        # Serve files from the 'web' directory instead of root
        root = os.path.abspath(WEB_DIR)
        
        # Strip query parameters / hash
        parsed_path = urllib.parse.urlparse(path).path
        
        # Prevent directory traversal
        normalized_path = os.path.normpath(parsed_path)
        words = normalized_path.split(os.sep)
        words = filter(None, words)
        
        filepath = root
        for word in words:
            if word in (os.curdir, os.pardir):
                continue
            filepath = os.path.join(filepath, word)
            
        # Default to index.html for root path
        if os.path.isdir(filepath):
            filepath = os.path.join(filepath, "index.html")
            
        return filepath

    def do_GET(self):
        if self.path == "/api/history":
            self.handle_get_history()
        elif self.path == "/api/destinations":
            self.handle_get_destinations()
        else:
            # Fallback to serving static files
            super().do_GET()

    def do_POST(self):
        if self.path == "/api/recommend":
            self.handle_post_recommend()
        else:
            self.send_error(404, "API route not found")

    def handle_get_destinations(self):
        dest_file = "data/destinations.txt"
        destinations = []
        if os.path.exists(dest_file):
            try:
                with open(dest_file, "r") as f:
                    lines = f.readlines()
                    for line in lines[1:]: # skip header
                        parts = line.strip().split(",")
                        if len(parts) >= 7:
                            destinations.append({
                                "name": parts[0],
                                "state": parts[1],
                                "category": parts[2],
                                "budget": float(parts[3]),
                                "days": int(parts[4]),
                                "best_season": parts[5],
                                "family_friendly": parts[6] == "Yes"
                            })
            except Exception as e:
                pass
        
        self.send_response(200)
        self.send_header("Content-Type", "application/json")
        self.send_header("Access-Control-Allow-Origin", "*")
        self.end_headers()
        self.wfile.write(json.dumps(destinations).encode('utf-8'))

    def handle_get_history(self):
        history_file = "data/trip_history.txt"
        trips = []
        if os.path.exists(history_file):
            try:
                with open(history_file, "r") as f:
                    lines = f.readlines()
                    for line in lines[1:]:  # Skip header
                        parts = line.strip().split(",")
                        if len(parts) >= 3:
                            trips.append({
                                "user": parts[0],
                                "destination": parts[1],
                                "date": parts[2]
                            })
            except Exception as e:
                pass

        self.send_response(200)
        self.send_header("Content-Type", "application/json")
        self.send_header("Access-Control-Allow-Origin", "*")
        self.end_headers()
        self.wfile.write(json.dumps(trips).encode('utf-8'))

    def handle_post_recommend(self):
        try:
            content_length = int(self.headers['Content-Length'])
            post_data = self.rfile.read(content_length)
            req_data = json.loads(post_data.decode('utf-8'))

            name = req_data.get("name", "Guest")
            budget = float(req_data.get("budget", 20000))
            days = int(req_data.get("days", 3))
            category_id = int(req_data.get("category", 1))
            travel_month = int(req_data.get("travel_month", 6))
            family_friendly = 1 if req_data.get("family_friendly", False) else 0

            root_dir = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
            executable_path = os.path.join(root_dir, "TravelGenie.exe" if sys.platform.startswith("win") else "TravelGenie")
            
            # Execute C Binary: ./TravelGenie --recommend <name> <budget> <days> <category_id> <travel_month> <family_friendly>
            cmd = [
                executable_path,
                "--recommend",
                name,
                str(budget),
                str(days),
                str(category_id),
                str(travel_month),
                str(family_friendly)
            ]

            print(f"Executing: {' '.join(cmd)}")
            result = subprocess.run(cmd, capture_output=True, text=True, cwd=root_dir)
            
            if result.returncode != 0:
                print("C Binary Error Output:", result.stderr)
                self.send_response(500)
                self.send_header("Content-Type", "application/json")
                self.end_headers()
                self.wfile.write(json.dumps({
                    "status": "error",
                    "message": "C Recommendation binary crashed or failed.",
                    "details": result.stderr
                }).encode('utf-8'))
                return

            c_output = result.stdout.strip()
            # The stdout should be a JSON string. Parse it to validate and return.
            try:
                json_data = json.loads(c_output)
                self.send_response(200)
                self.send_header("Content-Type", "application/json")
                self.send_header("Access-Control-Allow-Origin", "*")
                self.end_headers()
                self.wfile.write(c_output.encode('utf-8'))
            except json.JSONDecodeError:
                print("Failed to parse JSON from C output. Raw C Output:")
                print(c_output)
                self.send_response(500)
                self.send_header("Content-Type", "application/json")
                self.end_headers()
                self.wfile.write(json.dumps({
                    "status": "error",
                    "message": "C recommended output was not valid JSON.",
                    "raw_output": c_output
                }).encode('utf-8'))

            # Trigger a background weather refresh occasionally in Python if wanted, 
            # but C program already loads local cache from weather_output.txt

        except Exception as e:
            self.send_response(400)
            self.send_header("Content-Type", "application/json")
            self.end_headers()
            self.wfile.write(json.dumps({
                "status": "error",
                "message": str(e)
            }).encode('utf-8'))

def compile_c_binary():
    # Attempt to compile C binary on startup if missing
    root_dir = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    executable_path = os.path.join(root_dir, "TravelGenie.exe" if sys.platform.startswith("win") else "TravelGenie")
    exe_exists = os.path.exists(executable_path)
    if not exe_exists:
        print("C Executable missing. Running 'make' to compile TravelGenie...")
        try:
            res = subprocess.run(["make"], capture_output=True, text=True, cwd=root_dir)
            if res.returncode == 0:
                print("C binary compiled successfully.")
            else:
                # If make fails, try compiling using GCC directly
                print("Make failed. Attempting GCC compilation directly...")
                gcc_cmd = ["gcc", "-Wall", "-Wextra", "-std=c99", "-Iinclude", "main.c", 
                           "src/user.c", "src/destination.c", "src/recommendation.c", 
                           "src/hotel.c", "src/transport.c", "src/expense.c", 
                           "src/itinerary.c", "src/history.c", "src/weather.c", 
                           "src/common.c", "-o", executable_path]
                res_gcc = subprocess.run(gcc_cmd, capture_output=True, text=True, cwd=root_dir)
                if res_gcc.returncode == 0:
                    print("C binary compiled successfully via GCC.")
                else:
                    print("Compilation error via GCC:")
                    print(res_gcc.stderr)
        except Exception as e:
            print("Failed to run compiler. Ensure GCC is installed in your PATH.")
            print(str(e))

if __name__ == "__main__":
    compile_c_binary()
    print(f"Starting TravelGenie HTTP Server on http://localhost:{PORT}...")
    
    # Enable socket re-use to avoid port locking issues
    socketserver.TCPServer.allow_reuse_address = True
    with socketserver.TCPServer(("", PORT), TravelGenieHandler) as httpd:
        try:
            httpd.serve_forever()
        except KeyboardInterrupt:
            print("\nShutting down server...")
            httpd.server_close()
            sys.exit(0)
