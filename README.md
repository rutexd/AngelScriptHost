# Build

## Native Tools

1. AngelScript DLL (tested MSVC 2022):

    ```sh
    cd sdk\angelscript\sdk\angelscript\projects\msvc2022
    msbuild angelscript.vcxproj /t:Build /p:Configuration=Release;Platform=x64;ConfigurationType=DynamicLibrary;RuntimeLibrary=MultiThreadedDLL
    ```

2. Configure

    ```sh
    cmake -B build -S .
    ```

3. Build

    ```sh
    cmake --build build --config Release
    ```