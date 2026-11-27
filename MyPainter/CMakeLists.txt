cmake_minimum_required(VERSION 3.16)
project(MyPainter LANGUAGES CXX)

# Nastavenie štandardu C++ (pre starší kód je bezpečné C++11 alebo C++14)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Automatické spracovanie Qt súborov (moc, uic, rcc) namiesto priečinka GeneratedFiles
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Hľadanie Qt6 alebo Qt5 (podľa toho, čo máš nainštalované v systéme)
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# Zoznam zdrojových, hlavičkových a UI súborov
set(PROJECT_SOURCES
    main.cpp
    mypainter.cpp
    mypainter.h
    mypainter.ui
    mypainter.qrc
    graf.cpp
    graf.h
    graf2.cpp
    graf2.h
    paintwidget.cpp
    paintwidget.h
)

# Vytvorenie spustiteľného súboru (WIN32 zabezpečí, že na Windowse nevyskočí čierne konzolové okno)
add_executable(MyPainter WIN32 ${PROJECT_SOURCES})

# Prepojenie s Qt knižnicami
target_link_libraries(MyPainter PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
