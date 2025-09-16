#pragma once
#include <thread>
#include <atomic>
#include <regex>
#include <cstdio>
#include <string>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdio>
#include <string>
#include <iostream>
#include "display.cpp"
#include "colors.cpp"
#include "utils.cpp"


void launch_tunnel_generic(const std::string &cmd, const std::string &regex_str, std::atomic<bool> &stop_flag) {
    int pipefd[2];
    if(pipe(pipefd) == -1) return;

    pid_t pid = fork();
    if(pid == 0) {
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        dup2(pipefd[1], STDERR_FILENO);
        close(pipefd[1]);

        execl("/bin/sh", "sh", "-c", cmd.c_str(), nullptr);
        _exit(1);
    } else if(pid > 0) {
        close(pipefd[1]);

        char buffer[1024];
        std::string line;
        std::regex rgx(regex_str, std::regex::icase);
        bool url_found = false;

        FILE* stream = fdopen(pipefd[0], "r");
        while(!stop_flag && fgets(buffer, sizeof(buffer), stream)) {
            line = buffer;
            line.erase(line.find_last_not_of("\r\n") + 1);
            std::smatch match;
            if(std::regex_search(line, match, rgx)) {
                std::cout << Colors::CYAN << "[*] Your public URL: " << Colors::UNDERSCORE << match.str(0) << Colors::RESET << "\n";
                url_found = true;
            }
        }

        std::cout << Colors::RED << "[*] Tunnel stopped." << Colors::RESET << Colors::RESET;

        fclose(stream);
        int status;
        kill(pid, SIGTERM);
        waitpid(pid, &status, 0);
    }
}