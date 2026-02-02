from flask import Flask, jsonify, request
import serial

app = Flask(__name__)

# Configure Serial Port for RFID Receiver (Update with your device's port)
RFID_PORT = "COM3"  # Change to '/dev/ttyUSB0' for Linux
BAUD_RATE = 9600

# Mapping of RFID tag IDs to teacher locations
teacher_data = {
    "RFID123": {"name": "Dr. Sharma", "lat": 17.385, "lng": 78.486, "room": "Room 101"},
    "RFID456": {"name": "Prof. Verma", "lat": 17.390, "lng": 78.480, "room": "Lab 2"},
    "RFID789": {"name": "Ms. Reddy", "lat": 17.388, "lng": 78.482, "room": "Library"}
}

# Function to read RFID tag from the serial port
def read_rfid():
    try:
        ser = serial.Serial(RFID_PORT, BAUD_RATE, timeout=1)
        tag_id = ser.readline().decode('utf-8').strip()
        ser.close()
        return tag_id
    except Exception as e:
        print(f"Error reading RFID: {e}")
        return None

@app.route('/get_teacher_location', methods=['GET'])
def get_teacher_location():
    tag_id = read_rfid()
    if tag_id and tag_id in teacher_data:
        return jsonify(teacher_data[tag_id])
    return jsonify({"error": "Teacher not found"}), 404

if __name__ == '__main__':
    app.run(host="0.0.0.0", port=5000, debug=True)
