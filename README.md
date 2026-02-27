# Описание приложения
TradeAnalyzer читает данные из файлов и формирует метрики
# Требования
- Компилятор с поддержкой C++ стандарта версии 20 (например g++ версии 13.0)
- cmake
- git
- boost
- python3 (опционально, для запуска скрипта генерации create_csv_data.py)
# Сборка проекта
- cmake -S . -B build
- cmake --build build
# Запуск приложения
- cd build
- ./TradeAnalyzer --cfg=%Путь к конфигурации%
# Формат конфигурации
```toml  
[main]
# Путь к директории с входными CSV-файлами
input = 'input'
# Путь к директории для выходных CSV-файлов
# Если не указан, создается директория 'output' рядом с приложением
output = 'output'
# Список масок имен файлов для фильтрации
# Если список пустой, читаются все CSV-файлы из директории
filename_mask = ['level', 'trade', 'data']
# Список измеряемых метрик
# Параметры:
# name - название метрики, возможные значения median, mean, std deviation
# min_diff_notify - минимальная разница для уведомления
# Если список пустой, вычисляется метрика по умолчанию:
# name = 'median'
# min_diff_notify = 0.1
[[main.metrics]]
name = 'median'
[[main.metrics]]
name = 'mean'
min_diff_notify = 0.1
[[main.metrics]]
name = 'std deviation'

```
# Примеры
Ввод:
```csv   
receive_ts;exchange_ts;price;quantity;side
10;10;10;2;bid
20;11;20;2;ask
30;11;30;3;bid
40;10;40;2;ask
50;11;50;3;bid
```
Вывод (не точная реализация):
```csv   
receive_ts;price_median
10;0.00000000
20;0.00000000
30;30.00000000
40;30.00000000
50;30.00000000
```
