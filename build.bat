@echo off
echo Compilando Tetris...
g++ main.cpp -o Tetris.exe -mwindows -lgdi32 -static-libgcc -static-libstdc++
if %errorlevel% neq 0 (
    echo [ERRO] Falha na compilacao!
    exit /b %errorlevel%
)
echo [SUCESSO] Compilacao finalizada com sucesso!
echo Execute Tetris.exe para jogar.
