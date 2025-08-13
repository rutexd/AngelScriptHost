#include <iostream>
#include <string>
#include <direct.h> // For _getcwd on Windows

#include <angelscript.h>
#include <scriptbuilder.h>
#include <scriptstdstring.h>

// Function to be exposed to AngelScript
void print(const std::string& message)
{
    std::cout << message << std::endl;
}

int main()
{
    // Print current working directory for debugging
    char buffer[FILENAME_MAX];
    if (_getcwd(buffer, FILENAME_MAX) != nullptr)
    {
        std::cout << "Current Working Directory: " << buffer << std::endl;
    }
    else
    {
        std::cout << "Error getting current working directory." << std::endl;
    }

    int r;

    // Create the script engine
    asIScriptEngine* engine = asCreateScriptEngine();
    if (engine == 0)
    {
        std::cout << "Failed to create script engine." << std::endl;
        return 1;
    }

    // Configure the engine
    RegisterStdString(engine);

    // Register the C++ 'print' function with AngelScript
    r = engine->RegisterGlobalFunction("void print(const string &in)", asFUNCTION(print), asCALL_CDECL);
    if (r < 0)
    {
        std::cout << "Failed to register print function." << std::endl;
        engine->Release();
        return 1;
    }

    // Create a script builder
    CScriptBuilder builder;
    r = builder.StartNewModule(engine, "MyModule");
    if (r < 0)
    {
        std::cout << "Failed to start new module." << std::endl;
        engine->Release();
        return 1;
    }

    // Load the script file
    const char* scriptPath = "../scripts/hello.as";
    std::cout << "Attempting to load script: " << scriptPath << std::endl;
    r = builder.AddSectionFromFile(scriptPath);
    if (r < 0)
    {
        std::cout << "Failed to load script file: " << scriptPath << std::endl;
        engine->Release();
        return 1;
    }

    // Build the script module
    r = builder.BuildModule();
    if (r < 0)
    {
        std::cout << "Failed to build script module." << std::endl;
        engine->Release();
        return 1;
    }

    // Get the script function and execute it
    asIScriptContext* ctx = engine->CreateContext();
    if (ctx == 0)
    {
        std::cout << "Failed to create script context." << std::endl;
        engine->Release();
        return 1;
    }

    asIScriptFunction* func = engine->GetModule("MyModule")->GetFunctionByDecl("void main()");
    if (func == 0)
    {
        std::cout << "Failed to get script function 'main()'." << std::endl;
        ctx->Release();
        engine->Release();
        return 1;
    }

    ctx->Prepare(func);
    r = ctx->Execute();
    if (r != asEXECUTION_FINISHED)
    {
        std::cout << "Script execution failed or was aborted." << std::endl;
    }

    // Clean up
    ctx->Release();
    engine->Release();

    std::cout << "\nPress any key to exit." << std::endl;
    std::cin.get();

    return 0;
}
