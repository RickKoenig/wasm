cls

cmake --build build-win/debug --parallel 16
copy build-win\debug\engqtest.exe engqtest_d.exe

cmake --build build-win/release --parallel 16
copy build-win\release\engqtest.exe .

cmake --build build-web --parallel 16
copy build-web\engqtest.js .
copy build-web\engqtest.html .
copy build-web\engqtest.wasm .
copy build-web\engqtest.data .
