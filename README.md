cd 'C:\Folderrr\Stud\variant1'
$sources = Get-ChildItem .\src -Filter *.cpp | ForEach-Object FullName
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 -municode -static $sources -o variant1.exe
.\variant1.exe