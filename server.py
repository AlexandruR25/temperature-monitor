from flask import Flask, request, jsonify
from datetime import datetime
import csv, os

app = Flask(__name__)

CSV_FILE = "measurements.csv"

@app.route("/add", methods=["POST"])
def add():
    data = request.get_json(force=True, silent=True) or {}
    temp = data.get("temperature")
    hum  = data.get("humidity")

    if temp is None or hum is None:
        return jsonify({"status": "error", "message": "Missing temperature/humidity"}), 400

    row = {
        "timestamp": datetime.utcnow().isoformat() + "Z",
        "temperature": float(temp),
        "humidity": float(hum),
        "ip": request.remote_addr
    }

    file_exists = os.path.exists(CSV_FILE)
    with open(CSV_FILE, "a", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=row.keys())
        if not file_exists:
            writer.writeheader()
        writer.writerow(row)

    return jsonify({"status": "ok", "saved": row})

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000, debug=True)
