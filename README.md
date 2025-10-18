# ATIVIDADE_MD2_2025.2

- **Nome:** _Maria Eduarda Quaresma de Andrade_  
- **Matrícula:** _222037577_  
- **Docente:** _Cristiane Loesch de Souza Costa_  
- **Disciplina:** _Matemática Discreta 2 – 2025.1 (Universidade de Brasília)_


## Contexto/Objetivo da Atividade

Atividade da disciplina **MD2 (Matemática Discreta II)**, ministrada pela Profa. **Cristiane Loesch** na **Universidade de Brasília (UnB/FGA)**, com foco em implementar em **C/C++** algoritmos clássicos de **aritmética modular** e **teoria dos números**, registrando o passo a passo dos cálculos para fins didáticos. As tarefas cobrem: 

(1) **RSA** com fatoração por **ρ de Pollard** e aplicação de **Fermat/Euler**; 

(2) **sincronização de ciclos** via **MMC/CRT** no intervalo de 1 a 50; 

(3) **razão de eficiência** usando **τ(N)** e **σ(N)** após fatoração;

(4) exercícios de **consolidação de contas modulares** e análise **V/F**. 

A atividade reforça os tópicos:

- **Congruência e aritmética modular em ℤₙ**
- **MDC (Euclides) e inverso modular (Euclides Estendido)**
- **Pequeno Teorema de Fermat** e **Teorema de Euler**
- **Exponenciação modular rápida** (square-and-multiply) e redução de expoentes
- **Fatoração inteira** (trial division e **método ρ de Pollard**)
- **Funções aritméticas**: **τ(N)** (número de divisores) e **σ(N)** (soma dos divisores)
- **MMC** e **Teorema Chinês do Resto (CRT)** para sincronização de ciclos



## Questões Implementadas

### Questão 1 - Sistema RSA Completo

#### Sistema de criptografia RSA com três etapas:

- Etapa 1: Fatoração usando método ρ de Pollard

- Etapa 2: Geração de chaves pública e privada

- Etapa 3: Criptografia e descriptografia de mensagens

### Questão 2 - Chaves Periódicas

Sincronização de chaves com ciclos de ativação diferentes, encontrando o primeiro ano onde todas as chaves podem ser usadas simultaneamente.

### Questão 3 - Razão de Eficiência

Cálculo da razão σ(N)/τ(N) para um número N, onde:

- τ(N) = número total de divisores

- σ(N) = soma de todos os divisores

### Questão 4 - Divisão Modular e Congruência

Implementação de algoritmos modulares incluindo:

- Algoritmo de Euclides estendido

- Exponenciação modular

- Cálculo de inversos modulares

### Histórico de Versões 

| Versão | Data | Descrição | Autor(es) |
| :----: | :--: | :-------- | :-------- |
| `1.0`  | 17/010/2025 | Desenvolvimento da atividade | [Maria Eduarda](https://github.com/dudaa28) |