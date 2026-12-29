#include "../inc/Bomberman.h"

#include <filesystem>
#include <fstream>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

namespace fs = std::filesystem;

static fs::path executablePath(const char* program)
{
#ifdef _WIN32
   wchar_t path[32768];
   const DWORD length = GetModuleFileNameW(nullptr, path, 32768);
   if (length && length < 32768)
      return path;
#elif defined(__APPLE__)
   char path[4096];
   uint32_t size = sizeof(path);
   if (_NSGetExecutablePath(path, &size) == 0)
      return fs::canonical(path);
#elif defined(__linux__)
   std::error_code error;
   auto path = fs::read_symlink("/proc/self/exe", error);
   if (!error)
      return path;
#endif
   return fs::absolute(program);
}

int main(int argc, char** argv)
{
   try
   {
      const auto directory = executablePath(argc ? argv[0] : "penguin-blaster").parent_path();
      if (fs::is_directory(directory / "data"))
         fs::current_path(directory);

      bb::Bomberman bomberman;
      bomberman.run();
   }
   catch (const std::exception& e)
   {
      std::cerr << e.what() << '\n';
      std::ofstream("error.txt") << e.what();
      return 1;
   }
   return 0;
}
