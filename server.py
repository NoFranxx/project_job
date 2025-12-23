#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Сервер для приема жалоб от клиентского приложения
"""

from flask import Flask, request, jsonify
from flask_cors import CORS
from datetime import datetime
import json

app = Flask(__name__)
CORS(app)  # Разрешаем CORS запросы

# Хранилище жалоб (в реальном приложении это была бы база данных)
complaints_storage = []
next_complaint_id = 1

@app.route('/api/complaints', methods=['POST'])
def create_complaint():
    """
    Принимает POST запрос с данными о пациенте и жалобе
    """
    global next_complaint_id
    
    try:
        # Получаем JSON данные из запроса
        data = request.get_json()
        
        if not data:
            return jsonify({
                'success': False,
                'error': 'Отсутствуют данные в запросе'
            }), 400
        
        # Проверяем наличие обязательных полей
        if 'patient' not in data or 'complaint' not in data:
            return jsonify({
                'success': False,
                'error': 'Отсутствуют обязательные поля: patient или complaint'
            }), 400
        
        patient_data = data['patient']
        complaint_data = data['complaint']
        
        # Создаем ответ с подтверждением
        response_data = {
            'success': True,
            'message': 'Жалоба успешно принята. Ожидайте ответа от врача.',
            'complaintId': next_complaint_id,
            'patient': {
                'id': patient_data.get('id'),
                'name': patient_data.get('name'),
                'surname': patient_data.get('surname')
            },
            'complaint': {
                'id': next_complaint_id,
                'patientId': complaint_data.get('patientId'),
                'status': 'pending',
                'createdAt': complaint_data.get('createdAt', datetime.now().isoformat())
            },
            'receivedAt': datetime.now().isoformat()
        }
        
        # Сохраняем жалобу (в реальном приложении - в базу данных)
        complaint_record = {
            'id': next_complaint_id,
            'patient': patient_data,
            'complaint': complaint_data,
            'receivedAt': datetime.now().isoformat(),
            'status': 'pending'
        }
        complaints_storage.append(complaint_record)
        
        # Выводим информацию в консоль для отладки
        print(f"\n{'='*60}")
        print(f"Получена новая жалоба #{next_complaint_id}")
        print(f"{'='*60}")
        print(f"Пациент: {patient_data.get('name')} {patient_data.get('surname')}")
        print(f"Телефон: {patient_data.get('phone')}")
        print(f"Email: {patient_data.get('email')}")
        print(f"\nЖалоба:")
        print(f"  Комментарий: {complaint_data.get('comment', 'Не указано')}")
        print(f"  Температура: {complaint_data.get('temperature', 'N/A')} °C")
        print(f"  Вес: {complaint_data.get('weight', 'N/A')} кг")
        print(f"  Рост: {complaint_data.get('height', 'N/A')} см")
        print(f"  Давление: {complaint_data.get('bloodPressureSystolic', 'N/A')}/{complaint_data.get('bloodPressureDiastolic', 'N/A')}")
        print(f"{'='*60}\n")
        
        next_complaint_id += 1
        
        return jsonify(response_data), 200
        
    except json.JSONDecodeError:
        return jsonify({
            'success': False,
            'error': 'Неверный формат JSON'
        }), 400
    except Exception as e:
        print(f"Ошибка при обработке запроса: {str(e)}")
        return jsonify({
            'success': False,
            'error': f'Внутренняя ошибка сервера: {str(e)}'
        }), 500

@app.route('/api/complaints', methods=['GET'])
def get_complaints():
    """
    Возвращает список всех полученных жалоб
    Можно фильтровать по patientId: /api/complaints?patientId=1
    """
    patient_id = request.args.get('patientId', default=None, type=int)
    filtered = complaints_storage

    if patient_id is not None:
        filtered = [
            c for c in complaints_storage
            if (c.get('complaint', {}).get('patientId') == patient_id) or (c.get('patient', {}).get('id') == patient_id)
        ]

    return jsonify({
        'success': True,
        'count': len(filtered),
        'complaints': filtered
    }), 200

@app.route('/api/complaints/<int:complaint_id>', methods=['GET'])
def get_complaint(complaint_id):
    """
    Возвращает конкретную жалобу по ID
    """
    complaint = next((c for c in complaints_storage if c['id'] == complaint_id), None)
    
    if not complaint:
        return jsonify({
            'success': False,
            'error': 'Жалоба не найдена'
        }), 404
    
    return jsonify({
        'success': True,
        'complaint': complaint
    }), 200

@app.route('/api/health', methods=['GET'])
def health_check():
    """
    Проверка работоспособности сервера
    """
    return jsonify({
        'status': 'ok',
        'message': 'Сервер работает',
        'complaintsCount': len(complaints_storage)
    }), 200

@app.route('/', methods=['GET'])
def index():
    """
    Главная страница с информацией о сервере
    """
    return jsonify({
        'message': 'Сервер для приема жалоб пациентов',
        'endpoints': {
            'POST /api/complaints': 'Отправить жалобу',
            'GET /api/complaints': 'Получить список всех жалоб',
            'GET /api/complaints/<id>': 'Получить жалобу по ID',
            'GET /api/health': 'Проверка работоспособности'
        },
        'status': 'running'
    }), 200

if __name__ == '__main__':
    print("="*60)
    print("Сервер для приема жалоб пациентов")
    print("="*60)
    print("Сервер запущен на http://localhost:8080")
    print("API endpoint: POST http://localhost:8080/api/complaints")
    print("Для остановки нажмите Ctrl+C")
    print("="*60)
    
    # Запускаем сервер на порту 8080
    app.run(host='0.0.0.0', port=8080, debug=True)

