#include <iostream>
#include <filesystem>
#include <string>
#include <vector>
#include <windows.h>

namespace fs = std::filesystem;

bool isFontFile(const fs::path& path) {
    std::string ext = path.extension().string();
    for (auto& c : ext) c = tolower(c); // make lowercase
    return ext == ".ttf" || ext == ".otf" || ext == ".fon" || ext == ".woff" || ext == ".woff2";
}

int main() {
    try {
        // Get current directory
        fs::path currentPath = fs::current_path();
        fs::path targetDir = currentPath / "All Font";

        // Create "All Font" folder if it doesn't exist
        if (!fs::exists(targetDir)) {
            fs::create_directory(targetDir);
        }

        // Recursively iterate over files in current directory
        for (const auto& entry : fs::recursive_directory_iterator(currentPath)) {
            if (fs::is_regular_file(entry) && isFontFile(entry.path())) {
                fs::path destPath = targetDir / entry.path().filename();

                // If same name exists in target, rename it
                int counter = 1;
                while (fs::exists(destPath)) {
                    destPath = targetDir / (entry.path().stem().string() + "_" + std::to_string(counter) + entry.path().extension().string());
                    counter++;
                }

                fs::rename(entry.path(), destPath);
                std::cout << "Moved: " << entry.path() << " -> " << destPath << std::endl;
            }
        }

        std::cout << "\nAll font files have been moved to the 'All Font' folder.\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    system("pause");
    return 0;
}
