@echo off
echo ================================
echo  Auto-Injector - Lunar Client
echo ================================
echo.
echo [*] Este injetor funciona automaticamente:
echo     - Monitora processos Java a cada 5 segundos
echo     - Verifica o nome da janela para confirmar Lunar Client
echo     - Injeta automaticamente quando detectar
echo     - Nao precisa executar novamente
echo.
echo [!] IMPORTANTE: Execute como ADMINISTRADOR
echo.
pause

cd build/Release

echo [*] Iniciando monitoramento automatico...
echo [*] Pressione Ctrl+C para parar
echo.

injector.exe