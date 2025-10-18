/* Questão 02 -                      “Chaves Periódicas”
        Resolva o problema abaixo, inspirado no problema das “Cigarras Periódicas” da Maratona de
            Programação da SBC 2017 (Fase Regional, URI Online Judge / Beecrowd, Problema 2660).

    Aluna: Maria Eduarda Quaresma de Andrade
    Matrícula: 222037577*/

#include <stdio.h>

// Função para calcular MDC (Máximo Divisor Comum)
int calcularMDC(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Função para calcular MMC (Mínimo Múltiplo Comum)
int calcularMMC(int a, int b) {
    return (a * b) / calcularMDC(a, b);
}

// Função para calcular MMC de uma lista de números
int calcularMMCLista(int ciclos[], int n) {
    int mmc = ciclos[0];
    
    for (int i = 1; i < n; i++) {
        mmc = calcularMMC(mmc, ciclos[i]);
    }
    
    return mmc;
}

int main() {
    int N;
    int ciclos[10];
    
    printf("=== CHAVES PERIÓDICAS ===\n");
    printf("==========================\n");
    
    // Entrada do número de chaves
    printf("Digite o número de chaves (1-10): ");
    scanf("%d", &N);
    
    // Validação do número de chaves
    if (N < 1 || N > 10) {
        printf("Erro: Número de chaves deve estar entre 1 e 10.\n");
        return 1;
    }
    
    // Entrada dos ciclos
    printf("Digite os %d ciclos de ativação (2-20): ", N);
    for (int i = 0; i < N; i++) {
        scanf("%d", &ciclos[i]);
        
        // Validação dos ciclos
        if (ciclos[i] < 2 || ciclos[i] > 20) {
            printf("Erro: Cada ciclo deve estar entre 2 e 20.\n");
            return 1;
        }
    }
    
    printf("\n=== PROCESSAMENTO ===\n");
    printf("Chaves recebidas: ");
    for (int i = 0; i < N; i++) {
        printf("%d", ciclos[i]);
        if (i < N - 1) printf(", ");
    }
    printf("\n");
    
    // Calcular o MMC dos ciclos (ano de sincronização)
    int ano_sincronizacao = calcularMMCLista(ciclos, N);
    
    printf("MMC dos ciclos: %d\n", ano_sincronizacao);
    printf("Limite de anos: 1 a 50\n");
    
    // Verificar se o ano de sincronização está dentro do limite
    if (ano_sincronizacao > 0 && ano_sincronizacao <= 50) {
        printf("\n=== RESULTADO ===\n");
        printf("✓ Primeiro ano de sincronização: %d\n", ano_sincronizacao);
        
        // Mostrar verificação
        printf("\nVerificação:\n");
        for (int i = 0; i < N; i++) {
            printf("  Chave %d (ciclo %d): %d é múltiplo? %s\n", 
                   i + 1, ciclos[i], ano_sincronizacao,
                   (ano_sincronizacao % ciclos[i] == 0) ? "SIM" : "NÃO");
        }
    } else {
        printf("\n=== RESULTADO ===\n");
        printf("✗ Não é possível sincronizar todas as chaves nos primeiros 50 anos.\n");
        printf("O primeiro ano de sincronização seria %d, que está fora do limite.\n", ano_sincronizacao);
    }
    
    // Mostrar anos válidos para cada chave (opcional - para debug)
    printf("\n=== ANOS DE ATIVAÇÃO POR CHAVE (1-50) ===\n");
    for (int i = 0; i < N; i++) {
        printf("Chave %d (ciclo %d): ", i + 1, ciclos[i]);
        int count = 0;
        for (int ano = 1; ano <= 50; ano++) {
            if (ano % ciclos[i] == 0) {
                printf("%d", ano);
                count++;
                if (count < 5 && ano + ciclos[i] <= 50) printf(", ");
            }
        }
        printf("\n");
    }
    
    return 0;
}