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


void tunnel_launcher(const std::string &cmd, const std::string &regex_str, std::atomic<bool> &stop_flag) {
    int pipefd[2];
    if(pipe(pipefd) == -1) return;

    pid_t pid = fork();

    if(pid == 0) {

        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        dup2(pipefd[1], STDERR_FILENO);
        close(pipefd[1]);

        execl("/bin/sh", "sh", "-c", cmd.c_str(), nullptr);
        exit(1);

    } else if(pid > 0) {

        close(pipefd[1]);

        char buffer[1024];
        std::string line;
        std::regex rgx(regex_str, std::regex::icase);
        bool url_found = false;

        FILE* stream = fdopen(pipefd[0], "r");
        while(!stop_flag && fgets(buffer, sizeof(buffer), stream)) {

            line = buffer;
            std::smatch match;
            if(std::regex_search(line, match, rgx)) {
                std::cout << Colors::CYAN << "[*] Your public URL: " << Colors::UNDERSCORE << match.str(0) << Colors::RESET << "\n";
                url_found = true;
            }

        }

        std::cout << Colors::RED << "[*] Tunnel stopped.\n" << Colors::RESET << Colors::RESET;

        fclose(stream);
        int status;
        kill(pid, SIGTERM);
        waitpid(pid, &status, 0);

    }
}

void launch_tunnel(int choice, int port, std::atomic<bool> &stop_flag){

    std::string cmd, regex_str;
    switch(choice){
        case 0:
            regex_str = "https://[^\\s]+\\.trycloudflare\\.com";
            cmd = "cloudflared tunnel --url http://localhost:" + std::to_string(port);
            break;
        case 1:
            regex_str = "https://[^\\s]+\\.loca\\.lt";
            cmd = "lt --port " + std::to_string(port);
            break;
        case 2:
            regex_str = "https://[^\\s]+\\.lhr\\.life";
            cmd = "ssh -T -o StrictHostKeyChecking=no -R 80:localhost:" + std::to_string(port) + " localhost.run";
            break;
        default:
            std::cerr << Colors::RED << "[!] Unknown tunnel type." << Colors::RESET << "\n";
            stop_flag = true;
            break;
    }

    tunnel_launcher(cmd, regex_str, stop_flag);

}