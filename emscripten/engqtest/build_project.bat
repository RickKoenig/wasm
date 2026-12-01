cls

cmake --build build-win/debug
copy build-win\debug\engqtest.exe engqtest_d.exe

cmake --build build-win/release
copy build-win\release\engqtest.exe .

cmake --build build-web
copy build-web\engqtest.js .
copy build-web\engqtest.html .
copy build-web\engqtest.wasm .
copy build-web\engqtest.data .
