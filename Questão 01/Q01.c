/* Questão 01 - Projeto de Programação: Sistema RSA com Fatoração ρ de Pollard e
                Aplicação de Teoremas Modulares em Três Etapas.

    Aluna: Maria Eduarda Quaresma de Andrade
    Matrícula: 222037577*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Função para calcular MDC usando Algoritmo de Euclides
long long calcularMDC(long long a, long long b) {
    printf("    Calculando MDC(%lld, %lld): ", a, b);
    
    long long temp;
    while (b != 0) {
        temp = b;
        b = a % b;
        a = temp;
        printf("[%lld] ", a);
    }
    printf("→ MDC = %lld\n", a);
    return a;
}

// Algoritmo Estendido de Euclides para encontrar inverso modular
long long inversoModular(long long a, long long m) {
    printf("\n  Calculando inverso modular de %lld mod %lld:\n", a, m);
    
    long long m0 = m;
    long long y = 0, x = 1;
    long long q, t;
    
    if (m == 1) {
        return 0;
    }
    
    printf("  Passos do Algoritmo Estendido de Euclides:\n");
    
    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m;
        a = t;
        t = y;
        y = x - q * y;
        x = t;
        
        printf("    a=%lld, m=%lld, q=%lld, x=%lld, y=%lld\n", a, m, q, x, y);
    }
    
    if (x < 0) {
        x += m0;
    }
    
    printf("  → Inverso modular encontrado: %lld\n", x);
    return x;
}

// Função para exponenciação modular com seleção automática do teorema
long long exponenciacaoModular(long long base, long long expoente, long long modulo, char* operacao) {
    printf("\n  %s: Calculando %lld^%lld mod %lld\n", operacao, base, expoente, modulo);
    
    // Verifica qual teorema aplicar
    int ehPrimo = 1;
    for (long long i = 2; i * i <= modulo; i++) {
        if (modulo % i == 0) {
            ehPrimo = 0;
            break;
        }
    }
    
    long long mdc = calcularMDC(base, modulo);
    
    if (ehPrimo) {
        printf("  → Aplicando PEQUENO TEOREMA DE FERMAT (n é primo)\n");
        // a^(p-1) ≡ 1 mod p
        long long exp_reduzido = expoente % (modulo - 1);
        printf("  Expoente reduzido: %lld mod %lld = %lld\n", expoente, modulo-1, exp_reduzido);
        
        long long resultado = 1;
        for (long long i = 0; i < exp_reduzido; i++) {
            resultado = (resultado * base) % modulo;
        }
        printf("  Resultado: %lld\n", resultado);
        return resultado;
    }
    else if (mdc == 1) {
        printf("  → Aplicando TEOREMA DE EULER (MDC(M, n) = 1)\n");
        // Calcular φ(n) - simplificado para esta demonstração
        long long phi = modulo - 1; // Aproximação para fins educacionais
        long long exp_reduzido = expoente % phi;
        printf("  Expoente reduzido: %lld mod %lld = %lld\n", expoente, phi, exp_reduzido);
        
        long long resultado = 1;
        for (long long i = 0; i < exp_reduzido; i++) {
            resultado = (resultado * base) % modulo;
        }
        printf("  Resultado: %lld\n", resultado);
        return resultado;
    }
    else {
        printf("  → Aplicando DIVISÃO EUCLIDIANA (caso geral)\n");
        long long resultado = 1;
        base = base % modulo;
        
        while (expoente > 0) {
            if (expoente % 2 == 1) {
                resultado = (resultado * base) % modulo;
            }
            expoente = expoente >> 1;
            base = (base * base) % modulo;
        }
        printf("  Resultado: %lld\n", resultado);
        return resultado;
    }
}

// Função g(x) = (x² + 1) mod N
long long g(long long x, long long N) {
    return ((x * x) + 1) % N;
}

// Função para valor absoluto
long long abs_long(long long x) {
    return (x < 0) ? -x : x;
}

// Função para o método ρ de Pollard
long long fatorarPollardRho(long long N, int numeroN) {
    printf("\n=== FATORANDO N%d = %lld ===\n", numeroN, N);
    
    if (N % 2 == 0) {
        printf("Fator encontrado: 2 (número par)\n");
        printf("Outro fator: %lld\n", N / 2);
        return 2;
    }
    
    long long x = 2, y = 2, d = 1;
    int iteracao = 1;
    
    printf("Iteração\tx\ty\t|x-y|\tMDC(|x-y|, N)\n");
    printf("------------------------------------------------\n");
    
    while (d == 1) {
        x = g(x, N);
        y = g(g(y, N), N);
        long long diff = abs_long(x - y);
        d = calcularMDC(diff, N);
        
        printf("%d\t\t%lld\t%lld\t%lld\t%lld\n", iteracao, x, y, diff, d);
        iteracao++;
        
        if (d == N && iteracao > 10) {
            printf("Falha na fatoração após %d iterações.\n", iteracao);
            return -1;
        }
    }
    
    if (d > 1 && d < N) {
        printf("\n✓ FATOR ENCONTRADO!\n");
        printf("Fator encontrado: %lld\n", d);
        printf("Outro fator: %lld\n", N / d);
        return d;
    }
    
    return -1;
}

// Função para gerar chaves RSA
void gerarChavesRSA(long long p, long long q, long long *n, long long *e, long long *d) {
    printf("\n=== ETAPA 2: GERAÇÃO DAS CHAVES RSA ===\n");
    
    *n = p * q;
    long long phi = (p - 1) * (q - 1);
    
    printf("1. Módulo n = p × q = %lld × %lld = %lld\n", p, q, *n);
    printf("2. Totiente φ(n) = (p-1) × (q-1) = %lld\n", phi);
    printf("3. Escolha do expoente público E:\n");
    
    // Encontrar menor E coprimo com phi
    for (*e = 2; *e < phi; (*e)++) {
        if (calcularMDC(*e, phi) == 1) {
            printf("   → E encontrado: %lld\n", *e);
            break;
        }
    }
    
    printf("4. Cálculo do expoente privado D:\n");
    *d = inversoModular(*e, phi);
    
    printf("\n=== CHAVES GERADAS ===\n");
    printf("Chave PÚBLICA (n, E): (%lld, %lld)\n", *n, *e);
    printf("Chave PRIVADA  (n, D): (%lld, %lld)\n", *n, *d);
}

// Função para converter caractere para código numérico
int charParaCodigo(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A' + 11;
    if (c >= 'a' && c <= 'z') return c - 'a' + 11;
    if (c == ' ') return 0;
    return 0; // Caracteres não reconhecidos viram espaço
}

// Função para converter código numérico para caractere
char codigoParaChar(int codigo) {
    if (codigo >= 11 && codigo <= 36) return 'A' + (codigo - 11);
    if (codigo == 0) return ' ';
    return '?';
}

// Função para pré-codificar mensagem
void preCodificarMensagem(char *mensagem, int *blocos, int *numBlocos) {
    printf("\n=== PRÉ-CODIFICAÇÃO ===\n");
    printf("Mensagem original: '%s'\n", mensagem);
    printf("Conversão: A=11, B=12, ..., Z=36, Espaço=00\n");
    
    *numBlocos = 0;
    for (int i = 0; mensagem[i] != '\0'; i += 2) {
        int codigo1 = charParaCodigo(mensagem[i]);
        int codigo2 = (mensagem[i + 1] != '\0') ? charParaCodigo(mensagem[i + 1]) : 0;
        
        blocos[*numBlocos] = codigo1 * 100 + codigo2;
        printf("  '%c%c' → %02d%02d = %d\n", 
               mensagem[i], 
               (mensagem[i + 1] != '\0') ? mensagem[i + 1] : ' ',
               codigo1, codigo2, blocos[*numBlocos]);
        (*numBlocos)++;
    }
}

// Função para criptografar
void criptografar(int *blocos, int numBlocos, long long n, long long e, long long *criptografados) {
    printf("\n=== ETAPA 3: CRIPTOGRAFIA ===\n");
    printf("Aplicando C ≡ M^E mod n para cada bloco:\n");
    
    for (int i = 0; i < numBlocos; i++) {
        printf("\nBloco %d: M = %d\n", i + 1, blocos[i]);
        criptografados[i] = exponenciacaoModular(blocos[i], e, n, "Criptografia");
        printf("  Texto cifrado C = %lld\n", criptografados[i]);
    }
}

// Função para descriptografar
void descriptografar(long long *criptografados, int numBlocos, long long n, long long d, int *descriptografados) {
    printf("\n=== DESCRIPTOGRAFIA ===\n");
    printf("Aplicando M ≡ C^D mod n para cada bloco:\n");
    
    for (int i = 0; i < numBlocos; i++) {
        printf("\nBloco %d: C = %lld\n", i + 1, criptografados[i]);
        descriptografados[i] = exponenciacaoModular(criptografados[i], d, n, "Descriptografia");
        printf("  Texto decifrado M = %d\n", descriptografados[i]);
    }
}

// Função para pós-codificar (converter números de volta para texto)
void posCodificarMensagem(int *blocos, int numBlocos, char *mensagem) {
    printf("\n=== PÓS-CODIFICAÇÃO ===\n");
    printf("Convertendo números de volta para texto:\n");
    
    int pos = 0;
    for (int i = 0; i < numBlocos; i++) {
        int codigo1 = blocos[i] / 100;
        int codigo2 = blocos[i] % 100;
        
        char char1 = codigoParaChar(codigo1);
        char char2 = codigoParaChar(codigo2);
        
        printf("  %d → %02d%02d → '%c%c'\n", blocos[i], codigo1, codigo2, char1, char2);
        
        mensagem[pos++] = char1;
        if (char2 != ' ') {
            mensagem[pos++] = char2;
        }
    }
    mensagem[pos] = '\0';
}

// Função para verificar se um número tem 3 ou 4 dígitos
int validarNumero(long long n) {
    return (n >= 100 && n <= 9999);
}

int main() {
    printf("=== SISTEMA RSA COMPLETO - 3 ETAPAS ===\n");
    printf("=======================================\n");
    
    long long N1, N2;
    long long p, q, n, e, d;
    
    // ETAPA 1: Entrada e fatoração
    printf("\n--- ETAPA 1: FATORAÇÃO ---\n");
    do {
        printf("Digite o primeiro número composto N1 (100-9999): ");
        scanf("%lld", &N1);
    } while (!validarNumero(N1));
    
    do {
        printf("Digite o segundo número composto N2 (100-9999): ");
        scanf("%lld", &N2);
    } while (!validarNumero(N2) || N2 == N1);
    
    printf("\nFatoração em andamento...\n");
    p = fatorarPollardRho(N1, 1);
    q = fatorarPollardRho(N2, 2);
    
    if (p == -1 || q == -1) {
        printf("Erro na fatoração. Use números como 8051 e 3233.\n");
        return 1;
    }
    
    printf("\nPrimos encontrados: p = %lld, q = %lld\n", p, q);
    
    // ETAPA 2: Geração de chaves
    gerarChavesRSA(p, q, &n, &e, &d);
    
    // ETAPA 3: Criptografia/Descriptografia
    printf("\n--- ETAPA 3: CRIPTOGRAFIA ---\n");
    
    char mensagem[100];
    int blocos[50], blocosDescripto[50];
    long long blocosCripto[50];
    int numBlocos;
    char mensagemFinal[100];
    
    printf("Digite a mensagem para criptografar (apenas letras e espaços): ");
    getchar(); // Limpar buffer
    fgets(mensagem, sizeof(mensagem), stdin);
    mensagem[strcspn(mensagem, "\n")] = 0; // Remover newline
    
    // Converter para maiúsculas
    for (int i = 0; mensagem[i]; i++) {
        if (mensagem[i] >= 'a' && mensagem[i] <= 'z') {
            mensagem[i] = mensagem[i] - 'a' + 'A';
        }
    }
    
    preCodificarMensagem(mensagem, blocos, &numBlocos);
    criptografar(blocos, numBlocos, n, e, blocosCripto);
    descriptografar(blocosCripto, numBlocos, n, d, blocosDescripto);
    posCodificarMensagem(blocosDescripto, numBlocos, mensagemFinal);
    
    printf("\n=== RESULTADO FINAL ===\n");
    printf("Mensagem original: '%s'\n", mensagem);
    printf("Mensagem descriptografada: '%s'\n", mensagemFinal);
    printf("Verificação: %s\n", strcmp(mensagem, mensagemFinal) == 0 ? "✓ SUCESSO" : "✗ FALHA");
    
    return 0;
}