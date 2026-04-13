#pragma once
#include <string>
#include <map>
#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#endif

/**
 * @class InputHandler
 * @brief Cross-platform keyboard input handler for interactive simulation control
 *
 * Provides non-blocking keyboard input detection for real-time user interaction
 * during simulation runtime. Supports Windows and Unix-like systems.
 */
class InputHandler {
public:
    /**
     * @brief Check if a key has been pressed (non-blocking)
     * @return true if a key is available to read, false otherwise
     */
    static bool keyPressed();

    /**
     * @brief Get the pressed key without blocking
     * @return The character code of the pressed key, or 0 if no key pressed
     */
    static char getKey();

    /**
     * @brief Display available keyboard commands
     */
    static void showCommands();

    /**
     * @brief Get command description for a given key
     * @param key The key to look up
     * @return Description of what the key does
     */
    static std::string getCommandDescription(char key);

private:
    static const std::map<char, std::string> commands;
};
