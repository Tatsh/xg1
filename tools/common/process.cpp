#include "process.h"

#include <cstdlib>
#include <format>
#include <sys/wait.h>
#include <unistd.h>

namespace Tools::Common {

std::expected<void, Error> run(const Command &command) {
    if (command.arguments.empty()) {
        return std::unexpected(Error{ErrorCode::Process, "The command is empty."});
    }
    const std::string &program = command.arguments.front();
    std::vector<char *> arguments;
    arguments.reserve(command.arguments.size() + 1);
    for (const auto &argument : command.arguments) {
        arguments.push_back(const_cast<char *>(argument.c_str()));
    }
    arguments.push_back(nullptr);
    const pid_t child = fork();
    if (child < 0) {
        return std::unexpected(Error{ErrorCode::Process, std::format("Cannot start {}.", program)});
    }
    if (child == 0) {
        for (const auto &[name, value] : command.environment) {
            setenv(name.c_str(), value.c_str(), 1);
        }
        if (command.directory && chdir(command.directory->c_str()) != 0) {
            _exit(127);
        }
        execvp(arguments.front(), arguments.data());
        _exit(127);
    }
    int status = 0;
    if (waitpid(child, &status, 0) < 0) {
        return std::unexpected(
            Error{ErrorCode::Process, std::format("Cannot wait for {}.", program)});
    }
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        return std::unexpected(Error{ErrorCode::Process,
                                     std::format("{} failed with status {}.",
                                                 program,
                                                 WIFEXITED(status) ? WEXITSTATUS(status) : -1)});
    }
    return {};
}

} // namespace Tools::Common
