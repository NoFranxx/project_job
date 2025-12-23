# Структура проекта "Управление данными пациентов"

## Описание
Приложение на C++20 с Qt 6.10 для управления данными пациентов, создания жалоб и отправки их на сервер.

## Структура файлов

### C++ Классы (Backend)

#### `patient.h` / `patient.cpp`
- **Класс Patient**: Модель данных пациента
  - Свойства: id, name, surname, birthDate, phone, email
  - Метод: `fullName()` - возвращает полное имя

#### `complaint.h` / `complaint.cpp`
- **Класс Complaint**: Модель данных жалобы
  - Свойства: id, patientId, comment, temperature, weight, height, bloodPressureSystolic, bloodPressureDiastolic, createdAt, status
  - Методы: `toJson()`, `toJsonWithPatient()` - преобразование в JSON

#### `patientlistmodel.h` / `patientlistmodel.cpp`
- **Класс PatientListModel**: Модель списка пациентов для QML
  - Наследуется от `QAbstractListModel`
  - Методы: `addPatient()`, `removePatient()`, `get()`, `getById()`, `clear()`
  - Роли: IdRole, NameRole, SurnameRole, BirthDateRole, PhoneRole, EmailRole, FullNameRole

#### `apiclient.h` / `apiclient.cpp`
- **Класс ApiClient**: HTTP клиент для отправки данных на сервер
  - Использует `QNetworkAccessManager`
  - Метод: `sendComplaint()` - отправка жалобы на сервер
  - Сигналы: `complaintSent()`, `error()`
  - По умолчанию URL: `http://localhost:8080/api/complaints`

### QML Интерфейсы (Frontend)

#### `Main.qml`
- Главное окно приложения
- Содержит список пациентов
- Кнопки: "Добавить пациента", "Создать жалобу", "Редактировать", "Удалить"
- Инициализирует `PatientListModel` и `ApiClient`

#### `PatientForm.qml`
- Диалог для создания/редактирования пациента
- Поля: имя, фамилия, дата рождения, телефон, email
- Сигнал: `accepted(patientData)`

#### `ComplaintForm.qml`
- Диалог для создания жалобы
- Поля: комментарий, температура, вес, рост, артериальное давление (систолическое/диастолическое)
- Отправляет данные через `ApiClient`
- Сигнал: `complaintSent()`

### Основные файлы

#### `main.cpp`
- Точка входа приложения
- Регистрирует типы для QML: `Patient`, `Complaint`, `PatientListModel`, `ApiClient`
- Загружает `Main.qml`

#### `CMakeLists.txt`
- Конфигурация сборки проекта
- Требует Qt 6.8+ (Quick, Network)
- C++ стандарт: 20

## Функциональность

1. **Управление пациентами**
   - Создание нового пациента
   - Редактирование существующего пациента
   - Удаление пациента
   - Просмотр списка всех пациентов

2. **Создание жалоб**
   - Выбор пациента из списка
   - Заполнение формы жалобы (комментарий, показатели здоровья)
   - Отправка жалобы на сервер через HTTP POST запрос

3. **Отправка на сервер**
   - HTTP POST запрос на `/api/complaints`
   - Данные отправляются в формате JSON
   - Обработка ответа от сервера
   - Отображение сообщения об успешной отправке

## Формат данных для отправки на сервер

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

## Настройка сервера

По умолчанию приложение отправляет запросы на `http://localhost:8080/api/complaints`.

Для изменения URL сервера измените свойство `serverUrl` в `Main.qml`:
```qml
ApiClient {
    id: apiClientInstance
    serverUrl: "http://your-server.com/api/complaints"
}
```

## Сборка проекта

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Зависимости

- Qt 6.8+ (Quick, Network)
- C++ компилятор с поддержкой C++20
- CMake 3.16+

