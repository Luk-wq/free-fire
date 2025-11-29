# Desafio Free Fire – Tema 2

Trabalho da disciplina de Estrutura de Dados. O objetivo é implementar, em linguagem C, uma simulação simplificada de uma partida do jogo Free Fire, utilizando estruturas de dados dinâmicas (fila e lista ligada).

## Descrição do Programa

O sistema funciona como um gerenciador de partida:

- Existe uma **fila de espera** de jogadores.
- Quando a partida é iniciada, os jogadores da fila são movidos para uma **lista ligada** que representa os jogadores dentro da partida.
- Cada jogador possui:
  - nome
  - pontos de vida (HP)
  - valor máximo de ataque

O usuário pode:

- Cadastrar jogadores na fila de espera.
- Visualizar os jogadores na fila.
- Iniciar uma partida (movendo até um limite de jogadores da fila para a partida).
- Visualizar os jogadores presentes na partida.
- Simular rodadas de combate aleatórias entre jogadores da partida.
- A cada rodada, dois jogadores são escolhidos aleatoriamente e trocam tiros, perdendo HP. Jogadores que chegam a HP menor ou igual a zero são eliminados da lista.
- Quando resta apenas um jogador na lista da partida, ele é declarado vencedor.

## Estruturas de Dados Utilizadas

- **Fila (queue)** para armazenar os jogadores que aguardam para entrar na partida.
- **Lista ligada** para armazenar dinamicamente os jogadores que estão dentro da partida.
- Uso de `struct`, ponteiros, funções e gerenciamento dinâmico de memória (`malloc` e `free`).

## Como Compilar e Executar

É necessário ter o compilador GCC instalado.

### Windows (MinGW)

No terminal, dentro da pasta do projeto:

gcc main.c -o freefire.exe  
freefire.exe

### Linux / WSL / MacOS

gcc main.c -o freefire  
./freefire

## Observação

Este projeto tem finalidade acadêmica e foi desenvolvido para praticar conceitos de Estrutura de Dados com um tema lúdico baseado no jogo Free Fire.
