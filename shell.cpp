#include <iostream>
#include <vector>
#include <string>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>
#include <cstring>
using namespace std;

void shell_loop() {

    char *line;
    int status;
    char **args;

    do {

        cout << "> " << flush;
        line = shell_read_line();
        args = shell_split_line(line);
        status = shell_execute(args);

        delete[] line;
        delete[] args;

    }while(status);
}

int main(int argc, char **argv) {

    shell_loop();

    return EXIT_SUCCESS;
}


#define SHELL_RL_BUFSIZE 1024

char *shell_read_line(void){
    int c;
    int bufsize = SHELL_RL_BUFSIZE;
    char *buffer = new char[bufsize];
    int position = 0;


    if (!buffer){
        cerr << "Shell: allocation error" << endl;
        exit(EXIT_FAILURE);
    }

    while (1) {
        c = getchar();

        if (c == EOF || c == '\n') {
            buffer[position] = '\0';
            return buffer;
        }else{
            buffer[position] = c;
        }
        position++;

        if (position >= bufsize){
            bufsize += SHELL_RL_BUFSIZE;
            buffer = realloc(buffer, bufsize * sizeof(char));

            if (!buffer){
                cerr << "Shell: allocation error" << endl; 
                exit(EXIT_FAILURE);
            }
        }

    }

}

#define SHELL_TOK_BUFSIZE 1024
#define SHELL_TOK_DELIM "\t\r\n\a"

char **shell_split_line(char *line){
    int bufsize = SHELL_TOK_BUFSIZE;
    int position = 0;
    char **tokens = new char*[bufsize];
    char* token;

    if (!tokens) {
        cerr << "Shell: allocation error" << endl;
        exit(EXIT_FAILURE);

    }

    token = strtok(line, SHELL_TOK_DELIM);

    while(token != NULL) {
        tokens[position] = token;
        position++;

        if (position >= bufsize){
            bufsize += SHELL_TOK_BUFSIZE;
            tokens = realloc(tokens, bufsize * sizeof(char*));

            if (!tokens) {
                cerr << "Shell: allocation error" << endl;
                exit(EXIT_FAILURE);
            }

        }

        token = strtok(NULL, SHELL_TOK_DELIM);
    }

    tokens[position] = NULL;
    return tokens;
}


int shell_launch(char **args){
    pid_t pid, wpid;
    int status;

    pid = fork();

    if(pid == 0) {
        
        if (execvp(args[0], args) == -1) {
            perror("Shell");
        }

        exit(EXIT_FAILURE);

    } else if (pid < 0) {
        perror("Shell");
    }else {
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        }while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }

    return 1;
}

int shell_cd(char **args);
int shell_help(char **args);
int shell_exit(char **args);

char *builtin_str[] = {"cd", "help", "exit"};

int (*builtin_func[]) (char **){
    shell_cd,
    shell_help,
    shell_exit
};

int shell_num_builtins() {
    return sizeof(builtin_str) / sizeof(char *);
}

int shell_cd(char **args){

    if (args[1] == NULL){
        cerr << "Shell: expected argument to \"cd\"\n";

    }else {

        if (chdir(args[1]) != 0) {
            perror("shell");
        }

    }

    return 1;
}

int shell_help(char **args) {

    int i;
    cout << "Satyam's SHELL" << endl;
    cout << "Type program names and arguments, and hit enter." << endl;
    cout << "The following are built in:" << endl;

    for (i = 0; i < shell_num_builtins(); i++){
        cout << builtin_str[i] << endl;
    }

    cout << "Use the man command for information on other programs." << endl;

    return 1;

}

int shell_exit(char **args) {
    return 0;
}

int shell_execute(char **args) {

    int i;

    if (args[0] == NULL){
        return 1;
    }

    for (i = 0; i < shell_num_builtins(); i++){
        if (strcmp(args[0], builtin_str[i]) == 0){
            return *(builtin_func[i])(args);
        }
    }

    return shell_launch(args);

}
