/* Questão 03 -        “A Razão de Eficiência de um Número”
        Inspirado em recursos utilizados na solução de problemas de maratonas de programação.

    Aluna: Maria Eduarda Quaresma de Andrade
    Matrícula: 222037577*/

#include <stdio.h>
#include <math.h>

// Função para fatorar um número e calcular τ(N) e σ(N)
void calcularRazaoEficiencia(int N) {
    printf("\n=== CÁLCULO DA RAZÃO DE EFICIÊNCIA PARA N = %d ===\n", N);
    printf("================================================\n");
    
    if (N == 1) {
        printf("Caso especial: N = 1\n");
        printf("Divisores de 1: {1}\n");
        printf("τ(1) = 1\n");
        printf("σ(1) = 1\n");
        printf("Razão de Eficiência = σ(1) / τ(1) = 1.00 / 1.00 = 1.00\n");
        printf("\nRESULTADO FINAL: 1.00\n");
        return;
    }
    
    int n_temp = N;
    int fatores[100];   // armazena os fatores primos
    int expoentes[100]; // armazena os expoentes
    int num_fatores = 0;
    
    printf("\n--- PASSO 1: FATORAÇÃO PRIMA ---\n");
    
    // Fatoração por trial division
    for (int p = 2; p * p <= n_temp; p++) {
        if (n_temp % p == 0) {
            fatores[num_fatores] = p;
            expoentes[num_fatores] = 0;
            
            while (n_temp % p == 0) {
                expoentes[num_fatores]++;
                n_temp /= p;
            }
            printf("Fator primo: %d^%d\n", fatores[num_fatores], expoentes[num_fatores]);
            num_fatores++;
        }
    }
    
    // Se sobrou um número primo > 1
    if (n_temp > 1) {
        fatores[num_fatores] = n_temp;
        expoentes[num_fatores] = 1;
        printf("Fator primo: %d^%d\n", fatores[num_fatores], expoentes[num_fatores]);
        num_fatores++;
    }
    
    printf("\n--- PASSO 2: CÁLCULO DE τ(N) ---\n");
    printf("τ(N) = produto de (expoente + 1) para cada fator primo\n");
    
    long long tau = 1;
    printf("τ(%d) = ", N);
    for (int i = 0; i < num_fatores; i++) {
        printf("(%d + 1)", expoentes[i]);
        tau *= (expoentes[i] + 1);
        if (i < num_fatores - 1) printf(" × ");
    }
    printf(" = %lld\n", tau);
    
    printf("\n--- PASSO 3: CÁLCULO DE σ(N) ---\n");
    printf("σ(N) = produto de (p^(e+1) - 1) / (p - 1) para cada fator primo\n");
    
    long long sigma = 1;
    printf("σ(%d) = ", N);
    for (int i = 0; i < num_fatores; i++) {
        int p = fatores[i];
        int e = expoentes[i];
        
        // Calcular (p^(e+1) - 1) / (p - 1)
        long long termo = 1;
        long long potencia = 1;
        
        for (int j = 0; j <= e; j++) {
            termo += potencia;
            if (j < e) potencia *= p;
        }
        termo = (potencia * p - 1) / (p - 1); // fórmula correta
        
        printf("(%d^%d - 1)/(%d - 1)", p, e + 1, p);
        sigma *= termo;
        if (i < num_fatores - 1) printf(" × ");
    }
    printf(" = %lld\n", sigma);
    
    printf("\n--- PASSO 4: RAZÃO DE EFICIÊNCIA ---\n");
    printf("Razão = σ(N) / τ(N)\n");
    printf("Razão = %lld / %lld\n", sigma, tau);
    
    double razao = (double)sigma / tau;
    printf("Razão = %.2lf\n", razao);
    
    printf("\n=== RESULTADO FINAL ===\n");
    printf("Para N = %d:\n", N);
    printf("τ(%d) = %lld\n", N, tau);
    printf("σ(%d) = %lld\n", N, sigma);
    printf("Razão de Eficiência = %.2lf\n", razao);
}

// Versão simplificada apenas com o resultado (para o juiz online)
double calcularRazaoSimples(int N) {
    if (N == 1) return 1.0;
    
    long long tau = 1;
    long long sigma = 1;
    int n_temp = N;
    
    // Fatoração e cálculo simultâneo
    for (int p = 2; p * p <= n_temp; p++) {
        if (n_temp % p == 0) {
            int expoente = 0;
            long long soma_potencia = 1;
            long long potencia_atual = 1;
            
            while (n_temp % p == 0) {
                expoente++;
                potencia_atual *= p;
                soma_potencia += potencia_atual;
                n_temp /= p;
            }
            
            tau *= (expoente + 1);
            sigma *= soma_potencia;
        }
    }
    
    if (n_temp > 1) {
        tau *= 2;
        sigma *= (1 + n_temp);
    }
    
    return (double)sigma / tau;
}

int main() {
    int N;
    
    printf("=== QUESTÃO 3: RAZÃO DE EFICIÊNCIA ===\n");
    printf("======================================\n");
    
    printf("Digite um número inteiro N (1 ≤ N ≤ 100000): ");
    scanf("%d", &N);
    
    // Validação da entrada
    if (N < 1 || N > 100000) {
        printf("Erro: N deve estar entre 1 e 100000.\n");
        return 1;
    }
    
    // Versão detalhada com passo a passo
    calcularRazaoEficiencia(N);
    
    printf("\n--- VERSÃO SIMPLIFICADA (apenas resultado) ---\n");
    double resultado = calcularRazaoSimples(N);
    printf("Resultado: %.2lf\n", resultado);
    
    return 0;
}