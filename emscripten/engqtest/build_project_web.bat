cls

cmake --build build-web --parallel 16
copy build-web\engqtest.js .
copy build-web\engqtest.html .
copy build-web\engqtest.wasm .
copy build-web\engqtest.data .
