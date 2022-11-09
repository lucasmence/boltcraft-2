set smpath=%USERPROFILE%\Desktop\Boltcraft-2
set sevenZipPath=%PROGRAMFILES%\7-Zip\7z.exe

if not exist %smpath% mkdir %smpath%
if not exist %smpath%\data mkdir %smpath%\data
if not exist %smpath%\resources mkdir %smpath%\resources
if not exist %smpath%\log mkdir %smpath%\log
if not exist %smpath%\saves mkdir %smpath%\saves
if not exist %smpath%\crashlogs mkdir %smpath%\crashlogs

copy Release\boltcraft-classic.exe %smpath%\Boltcraft-2.exe
robocopy dlls %smpath% /E
robocopy data %smpath%\data /E
robocopy resources\fonts %smpath%\resources\fonts /E
robocopy resources\sounds %smpath%\resources\sounds /E
robocopy resources\sprites\abilities %smpath%\resources\sprites\abilities /E
robocopy resources\sprites\backgrounds %smpath%\resources\sprites\backgrounds /E
robocopy resources\sprites\environments %smpath%\resources\sprites\environments /E
robocopy resources\sprites\hud %smpath%\resources\sprites\hud /E
robocopy resources\sprites\items %smpath%\resources\sprites\items /E
robocopy resources\sprites\missiles %smpath%\resources\sprites\missiles /E
robocopy resources\sprites\props %smpath%\resources\sprites\props /E
robocopy resources\sprites\special %smpath%\resources\sprites\special /E
robocopy resources\sprites\terrain %smpath%\resources\sprites\terrain /E
robocopy resources\sprites\particles %smpath%\resources\sprites\particles /E
robocopy resources\sprites\cast %smpath%\resources\sprites\cast /E
robocopy resources\sprites\status %smpath%\resources\sprites\status /E
robocopy resources\sprites\shadows %smpath%\resources\sprites\shadows /E
robocopy resources\sprites\units %smpath%\resources\sprites\units /E
 
pause