cls

cmake --build build-win/debug
cmake --build build-win/release
copy build-win\debug\engSdlTest.exe engSdlTest_d.exe
copy build-win\release\engSdlTest.exe .

cmake --build build-web
copy build-web\engSdlTest.js .
copy build-web\engSdlTest.html .
copy build-web\engSdlTest.wasm .
copy build-web\engSdlTest.data .
