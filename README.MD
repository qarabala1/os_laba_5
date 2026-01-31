# Lab5 — Temperature Logger & Dashboard

## Сборка
**Windows:**  
> build.cmd

**Linux:**  
> ./build.sh


## Запуск
**Windows:**   
> запуск в директории `build`  
lab5.exe

**Linux:**
> запуск в директории `build`    
./lab5

## Что делает приложение
- Сохраняет каждое измерение в таблицу `measurements`.
- Каждые час и день записывает усреднённые значения в `hourly` и `daily`.
- HTTP API:
  - `GET /current` - последнее измерение (plain text)
  - `GET /stats/hour` - почасовые средние (JSON `[{ts, val}, ...]`)
  - `GET /stats/day` - суточные средние (JSON `[{ts, val}, ...]`)
  - `GET /log` - все измерения за последние 24 часа (JSON)


