pip install flask
from flask import Flask, request, jsonify
from flask_cors import CORS

app = Flask(__name__)
CORS(app)  # Allows frontend to make API calls

# Predefined teacher locations (Simulated Database)
teacher_locations = {
    "T101": "Room 101",
    "T102": "Library",
    "T103": "Cafeteria",
    "T104": "Lab 3",
    "T105": "Staff Room"
}

@app.route("/")
def home():
    return "TeachNav Backend Running!"

# Endpoint for students to fetch teacher location
@app.route("/get_location/<teacher_id>", methods=["GET"])
def get_location(teacher_id):
    location = teacher_locations.get(teacher_id, "Not Found")
    return jsonify({"teacher_id": teacher_id, "location": location})

if __name__ == "__main__":
    app.run(debug=True)
