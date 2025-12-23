# Сервер для приема жалоб

Простой HTTP сервер на Python для приема жалоб от клиентского приложения.

## Установка зависимостей

```bash
pip install -r requirements.txt
```

Или установите вручную:
```bash
pip install Flask flask-cors
```

## Запуск сервера

```bash
python server.py
```

Сервер запустится на `http://localhost:8080`

## API Endpoints

### POST /api/complaints
Принимает жалобу от клиента.

**Формат запроса:**
```json
{
  "patient": {
    "id": 1,
    "name": "Иван",
    "surname": "Иванов",
    "birthDate": "1990-01-01",
    "phone": "+1234567890",
    "email": "ivan@example.com"
  },
  "complaint": {
    "patientId": 1,
    "comment": "Описание жалобы",
    "temperature": 36.5,
    "weight": 70,
    "height": 170,
    "bloodPressureSystolic": 120,
    "bloodPressureDiastolic": 80,
    "createdAt": "2024-01-01T12:00:00.000Z",
    "status": "pending"
  }
}
```

**Ответ:**
```json
{
  "success": true,
  "message": "Жалоба успешно принята. Ожидайте ответа от врача.",
  "complaintId": 1,
  "patient": {
    "id": 1,
    "name": "Иван",
    "surname": "Иванов"
  },
  "complaint": {
    "id": 1,
    "patientId": 1,
    "status": "pending",
    "createdAt": "2024-01-01T12:00:00.000Z"
  },
  "receivedAt": "2024-01-01T12:00:05.123Z"
}
```

### GET /api/complaints
Возвращает список всех полученных жалоб.

### GET /api/complaints/<id>
Возвращает конкретную жалобу по ID.

### GET /api/health
Проверка работоспособности сервера.

## Примечания

- Сервер хранит жалобы в памяти (при перезапуске данные теряются)
- Для продакшена рекомендуется использовать базу данных
- CORS включен для работы с клиентским приложением
- Сервер выводит информацию о полученных жалобах в консоль

