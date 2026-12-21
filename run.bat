@echo off
setlocal

set "GXX=C:\Users\mateu\OneDrive\Pulpit\Gra p1\mingw64\bin\g++.exe"
set "INC=C:\Users\mateu\OneDrive\Pulpit\Gra p1\SFML-3.1.0\include"
set "LIB=C:\Users\mateu\OneDrive\Pulpit\Gra p1\SFML-3.1.0\lib"
set "OUT=sfml-app.exe"

if exist "%OUT%" del "%OUT%"

"%GXX%" -std=c++17 -Wall -Wextra -c main.cpp -I"%INC%" -o main.o || goto :error
"%GXX%" -std=c++17 -Wall -Wextra -c SilnikGry.cpp -I"%INC%" -o SilnikGry.o || goto :error
"%GXX%" -std=c++17 -Wall -Wextra -c Gracz.cpp -I"%INC%" -o Gracz.o || goto :error
"%GXX%" -std=c++17 -Wall -Wextra -c Kulka.cpp -I"%INC%" -o Kulka.o || goto :error
"%GXX%" -std=c++17 -Wall -Wextra -c ZlotyTrojkat.cpp -I"%INC%" -o ZlotyTrojkat.o || goto :error
"%GXX%" -std=c++17 -Wall -Wextra -c LogikaFali.cpp -I"%INC%" -o LogikaFali.o || goto :error

"%GXX%" main.o SilnikGry.o Gracz.o Kulka.o ZlotyTrojkat.o LogikaFali.o ^
    -o "%OUT%" -L"%LIB%" -lsfml-graphics -lsfml-window -lsfml-system || goto :error

echo Kompilacja OK, uruchamiam %OUT%...
"%OUT%"
pause
exit /b 0

:error
echo.
echo BLAD KOMPILACJI - %OUT% nie zostal utworzony.
pause
exit /b 1