# Documentação

Este documento terá toda a documentação necessária para entender a arquiteutra da VM, sendo dividido em seções neste documento

## Seções
1. Arquitetura
2. Instruções
3. Compilador e Interpretador
4. Otimização Futuras

## Arquitetura
A arquitetura da VM é uma máquina de pilha baseada em FORTH
A palavra da VM é de $16$ bits com sinal

Para a VM será considerada uma arquitetura de Von Neumann, uma troca de performance por possível segurança, residir tudo na mesma memória garante um foco maior em isolamento

Essa arquitetura possui duas pilhas 
- Pilha de dados - Armazena valores temporários e resultados de funções
- Pilha de endereços - Armazena endereços para chamadas de função e desvios

## Instruções
As instruções tem um tamanho fixo de $16$ bits, sendo divididos em
1. Instruções aritméticas e lógica - Realizam operações aritméticas e lógicas
2. Instrções de desvio - Usadas para rotinas e deslocar pc
3. Instruções de memória - Realizam escrita e leitura na memória
4. Instruções de manipulação - Realizam manipulações na pilha de dados

O seguinte formato é usado para as instruções:
XXYYYYYYYYYYYYYY

- XX = 00 - Indica que é a instrução PUSH (1 operando)
    - O YYYYYYYYYYYYYY é usado para o imediato
- XX = 11 - Indica que é uma instrução sem operandos
    - O YYYYYYYYYYYYYY é usado para definir a instrução
- Outros valores como de XX para 01 e 10 é considerado inválido

No total são 32 instruções

| OPCODE | Efeito |
| :---: | :--- |
| PUSH | Empilha o valor presente na instrução | 
| NOP  | Não faz nada |
| DROP/POP | Desempilha valor |
| ADD | Desempilha duas palavras, soma e empilha resultado
| SUB |
| SHR |
| SHL |
|     |
|     |

## Compilador e Interpretador
O compilador deve ter suporte a todas as instruções, o compilador deve ter suporte a dois tipos de arquivos: código fonte e bytecode binário

Quando não tem nenhum argumento considera o REPL

### Bytecode binário
Tem o seguinte cabeçalho:

1. Número mágico 'FH' (2 bytes)
2. Endereço de entrada (2 bytes)
3. Tamanho total do código (2 bytes)
4. Quantidade de palavras (2 bytes)
5. Dicionário

## Otimizações futuras
- Cache de pilha em forma de registradores
- Alocação estática de toda a memória
- Testes para radiação
- Otimização do compilador

