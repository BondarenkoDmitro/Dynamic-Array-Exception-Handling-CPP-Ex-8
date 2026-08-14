# Dynamic Array with Exception Handling (C++)

### Variant 3: Implement exception handling for dynamic array operations using Exception class

For the task from laboratory work № 5, implement exception handling using the Exception class.

#### Laboratory Work Requirements:

1. Study the basic principles of error handling (exceptional situations) using C++ lecture notes and additional literature.

2. Execute individual tasks according to variant number using C++ programming language.

3. Create a base Exception class and corresponding derived classes that allow handling the following exceptional situations:
   - **a) Errors in input/output streams**, specifically when working with files
   - **b) Errors in arithmetic operations** (division by zero)
   - **c) Errors in dynamic memory allocation** when overloading new and delete operators

4. Add the Exception class to the program and demonstrate handling of exceptional situations.

5. Draw conclusions. Answer control questions.

#### Features:

- Custom Exception class with error code handling
- Derived exception classes for different error types
- Try-catch exception handling mechanisms
- Dynamic array operations with exception safety
- File I/O operations with error handling
- Memory allocation error handling
- Interactive menu system with exception handling
- Memory cleanup and resource management

#### Exceptional Situations Handled:

- **Error Code 1:** Division by zero in arithmetic operations
- **Error Code 2:** Dynamic memory allocation failure (bad_alloc)
- **Error Code 3:** File opening errors in I/O operations
- **Default:** Unknown errors

#### Supported Operations:

- Create dynamic arrays with exception handling
- Input/output arrays via console with validation
- Save arrays to files with error checking
- Load arrays from files with error recovery
- Copy arrays using assignment operator with exception safety
- All operations wrapped in try-catch blocks

---

# Динамический массив с обработкой исключений (C++)

### Вариант 3: Реализовать обработку исключительных ситуаций для операций с динамическими массивами с использованием класса Exception

Для задания из лабораторной работы № 5 выполнить обработку исключительных ситуаций с использованием класса Exception.

#### Требования лабораторной работы:

1. Изучить основные принципы обработки ошибок (исключительных ситуаций) используя конспекты лекций C++ и дополнительную литературу.

2. Выполнить индивидуальные задания в соответствии с номером варианта, используя язык программирования C++.

3. Создать базовый класс Exception и соответствующие производные классы, которые позволяют обрабатывать следующие исключительные ситуации:
   - **a) Ошибки при работе с потоками ввода/вывода**, в частности при работе с файлами
   - **b) Ошибки арифметических операций** (деление на 0)
   - **c) Ошибки выделения динамической памяти** при перегрузке операторов new и delete

4. Добавить класс Exception в программу и продемонстрировать обработку исключительных ситуаций.

5. Сделать выводы. Ответить на контрольные вопросы.

#### Возможности:

- Пользовательский класс Exception с обработкой кодов ошибок
- Производные классы исключений для различных типов ошибок
- Механизмы обработки исключений try-catch
- Операции с динамическими массивами с обеспечением безопасности исключений
- Операции файлового ввода-вывода с обработкой ошибок
- Обработка ошибок выделения памяти
- Интерактивное меню системы с обработкой исключений
- Очистка памяти и управление ресурсами

#### Обрабатываемые исключительные ситуации:

- **Код ошибки 1:** Деление на ноль в арифметических операциях
- **Код ошибки 2:** Сбой выделения динамической памяти (bad_alloc)
- **Код ошибки 3:** Ошибки открытия файлов при операциях ввода-вывода
- **По умолчанию:** Неизвестные ошибки

#### Поддерживаемые операции:

- Создание динамических массивов с обработкой исключений
- Ввод/вывод массивов через консоль с валидацией
- Сохранение массивов в файлы с проверкой ошибок
- Загрузка массивов из файлов с восстановлением при ошибках
- Копирование массивов с использованием оператора присваивания с обеспечением безопасности исключений
- Все операции обернуты в блоки try-catch
