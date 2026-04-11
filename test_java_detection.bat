@echo off
echo ================================
echo  Teste de Detecao Java - Lunar Client
echo ================================
echo.
echo [!] IMPORTANTE: Abra o Lunar Client e ENTRE EM UM MUNDO
echo [!] O processo Java so aparece quando o jogo esta rodando
echo.
pause
echo.
echo [*] Procurando processos Java...
echo.

cd build/Release
injector.exe

echo.
echo ================================
echo.
echo [*] Verifique o arquivo injector.log para detalhes
echo [*] Se nao detectou, certifique-se de que:
echo     1. Lunar Client esta ABERTO
echo     2. Voce ENTROU em um mundo/servidor
echo     3. O processo javaw.exe esta rodando
echo.
pause