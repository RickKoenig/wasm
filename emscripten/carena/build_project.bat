cls

cmake --build build-win/debug
cmake --build build-win/release
copy build-win\debug\carena.exe carena_d.exe
copy build-win\release\carena.exe .

cmake --build build-web
copy build-web\carena.js .
copy build-web\carena.html .
copy build-web\carena.wasm .
copy build-web\carena.data .
