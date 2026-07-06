#include <cstdio>

int main() {
    int c;
    
    while ((c = getchar()) != EOF) {
        // Pula espaços em branco entre casos de teste
        while (c == ' ' || c == '\n' || c == '\r' || c == '\t') {
            c = getchar();
            if (c == EOF) return 0;
        }
        
        int resp = 0;
        bool valido = true;
        
        // Processa a string caractere por caractere
        do {
            if (c == '(') {
                resp++;
            } else if (c == ')') {
                resp--;
                if (resp < 0) {
                    valido = false;
                    // Consome o resto da linha
                    while ((c = getchar()) != '\n' && c != EOF);
                    break;
                }
            }
            c = getchar();
        } while (c != '\n' && c != EOF);
        
        if (valido && resp == 0) {
            puts("correct");
        } else {
            puts("incorrect");
        }
    }
    
    return 0;
}