/* Questão 04 -        Questão bônus

    Aluna: Maria Eduarda Quaresma de Andrade
    Matrícula: 222037577*/

#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#endif

// Função para calcular o máximo divisor comum (MDC) com exibição dos passos
int mdcComPassos(int a, int b) {
    int resto;
    while (b != 0) {  // [1] - b deve ser diferente de zero para continuar o loop
        resto = a % b;
        printf("Algoritmo de Euclides: %d mod %d = %d\n", a, b, resto);
        a = b;
        b = resto;  // [2] - atualiza b com o resto da divisão
    }
    return a;
}

int inverseModular(int a, int m) {
    int m0 = m, t, q;
    int x0 = 0, x1 = 1;
    int A = a, B = m;

    if (m == 1) return 0;  // [3] - Caso base: se m = 1, não há inverso (ou é 0)

    while (m != 0) {
        q = a / m;
        t = m;
        m = a % m;
        a = t;

        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0)
        x1 += m0;  // [4] - Torna o resultado positivo se for negativo
    printf("\nSubstituindo, temos que o inverso de %d em %d é %d.\n\n", A, B, x1);
    return x1;
}

int powMod(int base, int exp, int mod) {
    long long res = 1;
    long long b = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1)  // [5] - verifica se o número é ímpar (resto da divisão por 2 é 1)
            res = (res * b) % mod;
        b = (b * b) % mod;
        exp >>= 1;
    }
    return (int)res;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    int H, G, Zn, x, n1;

    printf("Insira H: ");
    scanf("%d", &H);
    printf("Insira G: ");
    scanf("%d", &G);
    printf("Insira Zn: ");
    scanf("%d", &Zn);
    printf("Insira x: ");
    scanf("%d", &x);
    printf("Insira n1: ");
    scanf("%d", &n1);
    printf("\n");

    int inverse = inverseModular(G, Zn);  // [6] - Calcula o inverso modular de G em Zn
    int a = (H * inverse) % Zn;

    printf("Executando a multiplicação modular: %d * %d mod %d = %d\n", H, inverse, Zn, a);
    printf("Sendo %d o inverso de %d.\n", inverse, G);

    int resultado = powMod(a, x, n1);  // [7] - Calcula a^x mod n1 usando exponenciação modular
    printf("Valor final da congruência: %d\n", resultado);

    return 0;
}

/*Saída com os valores: H: 7, G: 3, Zn: 11, x: 10, n1: 13

RESULTADO: 4*/
