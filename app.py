from flask import Flask, request, jsonify, send_from_directory
import json
import os
from datetime import datetime

app = Flask(__name__, static_folder='.', static_url_path='')

DATA_FILE = 'leave_records.json'

def load_records():
    if not os.path.exists(DATA_FILE):
        return []
    try:
        with open(DATA_FILE, 'r') as f:
            return json.load(f)
    except (json.JSONDecodeError, FileNotFoundError):
        return []

def save_records(records):
    with open(DATA_FILE, 'w') as f:
        json.dump(records, f, indent=2)

@app.route('/')
def index():
    return send_from_directory('.', 'index.html')

@app.route('/style.css')
def styles():
    return send_from_directory('.', 'style.css')

@app.route('/api/records', methods=['GET'])
def get_records():
    records = load_records()
    return jsonify(records)

@app.route('/api/records', methods=['POST'])
def add_record():
    data = request.json
    records = load_records()
    
    new_record = {
        'id': len(records) + 1,
        'studentName': data.get('studentName', ''),
        'rollNumber': data.get('rollNumber', ''),
        'roomNumber': data.get('roomNumber', ''),
        'dateOfLeave': data.get('dateOfLeave', ''),
        'timeOut': data.get('timeOut', ''),
        'expectedReturn': data.get('expectedReturn', ''),
        'purpose': data.get('purpose', ''),
        'hasReturned': False,
        'createdAt': datetime.now().isoformat()
    }
    
    records.append(new_record)
    save_records(records)
    
    return jsonify({'success': True, 'record': new_record})

@app.route('/api/records/search', methods=['GET'])
def search_records():
    query = request.args.get('q', '').lower()
    search_type = request.args.get('type', 'roll')
    records = load_records()
    
    if search_type == 'roll':
        results = [r for r in records if query in r['rollNumber'].lower()]
    else:
        results = [r for r in records if query in r['studentName'].lower()]
    
    return jsonify(results)

@app.route('/api/records/<roll_number>/return', methods=['PUT'])
def mark_return(roll_number):
    records = load_records()
    found = False
    
    for record in records:
        if record['rollNumber'].lower() == roll_number.lower():
            record['hasReturned'] = True
            record['returnedAt'] = datetime.now().isoformat()
            found = True
            break
    
    if found:
        save_records(records)
        return jsonify({'success': True, 'message': 'Student marked as returned'})
    else:
        return jsonify({'success': False, 'message': 'Record not found'}), 404

@app.route('/api/records/<roll_number>', methods=['DELETE'])
def delete_record(roll_number):
    records = load_records()
    original_count = len(records)
    records = [r for r in records if r['rollNumber'].lower() != roll_number.lower()]
    
    if len(records) < original_count:
        save_records(records)
        return jsonify({'success': True, 'message': 'Record deleted'})
    else:
        return jsonify({'success': False, 'message': 'Record not found'}), 404

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000, debug=True)
