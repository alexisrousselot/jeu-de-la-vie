@echo off
chcp 65001 >nul
cd /d "%~dp0.."
set "PATH=%CD%\external\SFML\bin;C:\msys64\ucrt64\bin;%PATH%"

if not exist "bin\jeu_de_la_vie.exe" (
    echo Compilation de bin\jeu_de_la_vie.exe...
    if not exist "bin\app.res" (
        windres.exe bin\app.rc -O coff -o bin\app.res
    )
    g++ -std=c++17 -Iinclude -Iexternal/SFML/include src/main.cpp src/Menu.cpp src/cellule.cpp src/etat.cpp src/grille.cpp src/jeu.cpp src/fichier.cpp src/sauvegarde.cpp src/GUI.cpp src/console.cpp src/test.cpp bin\app.res -Lexternal/SFML/lib -lsfml-graphics -lsfml-window -lsfml-system -o bin\jeu_de_la_vie.exe
    if errorlevel 1 (
        echo Erreur lors de la compilation.
        pause
        exit /b 1
    )
)

bin\jeu_de_la_vie.exe
if errorlevel 1 (
    pause
    exit /b 1
)
