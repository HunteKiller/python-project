# Графический калькулятор СЛАУ (C++/Qt)

Многофайловый C++ проект для решения систем линейных алгебраических уравнений (СЛАУ) с графическим интерфейсом на Qt Widgets. Поддерживаются методы:
- Метод Гаусса (с частичным выбором главного элемента)
- LU-разложение (LUP)
- Итерационные: Якоби и Зейдель

Отображаются решение, невязка, число итераций (для итерационных методов), а также диагностические сообщения.

## Зависимости
- CMake >= 3.16
- C++17
- Qt6 Widgets (предпочтительно) или Qt5 Widgets

Установка (Ubuntu/Debian):
```bash
sudo apt update
# Предпочтительно Qt6
sudo apt install -y cmake qt6-base-dev qt6-base-dev-tools
# Если Qt6 недоступен, можно Qt5
# sudo apt install -y cmake qtbase5-dev qtbase5-dev-tools
```

## Сборка и запуск
```bash
mkdir -p build
cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . -j
./SLAUCalc
```

Если CMake не нашёл Qt6, он попробует найти Qt5.

## Структура проекта
```
/workspace
  ├── CMakeLists.txt
  ├── README.md
  └── src
      ├── main.cpp
      ├── gui
      │   ├── MainWindow.h
      │   ├── MainWindow.cpp
      │   ├── MatrixInputWidget.h
      │   └── MatrixInputWidget.cpp
      ├── solver
      │   ├── LinearSolver.h
      │   ├── Matrix.h
      │   ├── Matrix.cpp
      │   ├── GaussianElimination.h
      │   ├── GaussianElimination.cpp
      │   ├── LUDecomposition.h
      │   ├── LUDecomposition.cpp
      │   ├── IterativeSolver.h
      │   └── IterativeSolver.cpp
      └── utils
          ├── Utils.h
          └── Utils.cpp
```

## Формат файла матрицы
Простой текстовый формат для загрузки/сохранения:
```
N
A[0,0] A[0,1] ... A[0,N-1]
...
A[N-1,0] ...      A[N-1,N-1]
B[0] B[1] ... B[N-1]
```
Например, для N=3:
```
3
4 1 2
0 3 -1
2 0 5
7 2 1
```

## Лицензия
MIT