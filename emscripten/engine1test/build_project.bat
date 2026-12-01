cls

cmake --build build-win/debug
cmake --build build-win/release
copy build-win\debug\engine1test.exe engine1test_d.exe
copy build-win\release\engine1test.exe .

cmake --build build-web
copy build-web\engine1test.js .
copy build-web\engine1test.html .
copy build-web\engine1test.wasm .
copy build-web\engine1test.data .
