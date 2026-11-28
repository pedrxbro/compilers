# Compiladores

Projeto desenvolvido para a disciplina de **Compiladores** do curso de **Ciência da Computação** da **UNIVALI – Campus Itajaí**.

## Alunos

- João Victor da Silva
- Pedro Henrique de Paula Cordeiro

## Sobre o projeto

Este projeto implementa uma IDE para análise léxica, sintática e semântica de uma linguagem desenvolvida durante a disciplina de Compiladores.

Os analisadores foram construídos com auxílio do **WebGALS** e integrados a uma aplicação desktop desenvolvida em **C++ com Qt Widgets**.

O escopo do projeto contempla as funcionalidades desenvolvidas até a **M3.2 — Geração de Código III**, incluindo:

- análise léxica;
- análise sintática;
- ações semânticas;
- tabela de símbolos;
- controle de escopos;
- verificação de declaração e visibilidade de identificadores;
- verificação de unicidade;
- controle de uso e inicialização;
- sistema de compatibilidade de tipos;
- visualização da tabela de símbolos na IDE;
- geração de Assembly para a arquitetura BIP;
- entrada, saída e atribuições;
- operações aritméticas e bit a bit;
- acesso a variáveis e vetores;
- expressões relacionais e lógicas;
- condicionais `se` e `se/senao`;
- laços `enquanto`, `faca/ate` e `para`;
- estruturas de controle aninhadas;
- definição e chamada de procedimentos;
- definição e chamada de funções;
- passagem de parâmetros por cópia;
- validação de quantidade, ordem e tipos dos argumentos;
- retorno de funções em expressões e atribuições;
- preservação de temporários durante chamadas;
- diagnóstico de operações não suportadas.

## Fluxo da aplicação

    Código-fonte
        ↓
    MainWindow
        ↓
    CompilerService
        ↓
    Lexico
        ↓
    Sintatico
        ↓
    Ações semânticas
        ↓
    Semantico
        ↓
    Tabela de símbolos
        ↓
    Escopos
        ↓
    Sistema de tipos
        ↓
    Representação intermediária BIP
        ↓
    Geração de Assembly BIP
        ↓
    AnalysisResult
        ↓
    MainWindow
        ↓
    Mensagens, tabela de símbolos e Assembly BIP

A interface gráfica não acessa diretamente os componentes internos do compilador.

Toda a execução da análise e da geração de código é centralizada no `CompilerService`.

## Funcionalidades da IDE

A IDE possui:

- editor de código-fonte;
- fonte tamanho 14 no editor;
- botão para compilar o programa;
- área de mensagens e depuração;
- fonte tamanho 14 na área de mensagens;
- exibição de erros léxicos;
- exibição de erros sintáticos;
- exibição de erros semânticos;
- exibição de avisos semânticos;
- exibição de erros de geração BIP;
- indicação da posição do erro quando disponível;
- tabela visual de símbolos;
- exibição do Assembly BIP gerado.

A tabela de símbolos apresenta:

- nome;
- tipo;
- modalidade;
- escopo;
- estado de inicialização;
- estado de uso.

O Assembly somente é disponibilizado quando todas as etapas da compilação terminam com sucesso.

Uma compilação inválida não deve reutilizar o Assembly de uma compilação anterior.

## Análise semântica

A M2.1 acrescenta ações semânticas à gramática utilizada pelo WebGALS.

O analisador realiza as seguintes verificações:

- inserção dos identificadores na tabela de símbolos;
- armazenamento do tipo do identificador;
- armazenamento da modalidade;
- armazenamento do escopo;
- declaração antes do uso;
- visibilidade entre escopos;
- unicidade dentro do mesmo escopo;
- aviso de identificadores declarados e não utilizados;
- aviso de identificadores utilizados antes da inicialização;
- compatibilidade de tipos nas expressões;
- compatibilidade de tipos nas atribuições.

A M3.2 acrescenta verificações relacionadas às sub-rotinas:

- existência da rotina chamada;
- quantidade de argumentos;
- ordem dos parâmetros formais;
- compatibilidade entre argumentos e parâmetros;
- compatibilidade do retorno da função;
- proibição de procedimentos utilizados como operandos;
- preservação dos contextos semânticos de chamadas aninhadas.

As regras de compatibilidade reutilizam o sistema implementado em `SemanticTable`.

## Identificadores

A tabela de símbolos trabalha com as seguintes modalidades:

- variável;
- vetor;
- parâmetro;
- função.

Procedimentos também são representados como sub-rotinas na tabela, utilizando tipo de retorno `void`.

Os parâmetros possuem informações de posição formal, permitindo que sejam recuperados na ordem correta da declaração.

## Escopos

Os escopos são organizados hierarquicamente.

A estrutura básica é:

    global
        ├── função/procedimento
        │       └── blocos internos
        │
        └── blocos internos do programa principal

A busca de identificadores ocorre a partir do escopo atual em direção aos seus escopos pais.

Dessa forma:

- identificadores do escopo pai podem ser utilizados pelos filhos;
- identificadores de blocos internos não vazam para o escopo pai;
- identificadores de escopos irmãos não são visíveis entre si;
- o mesmo nome pode existir em escopos diferentes;
- o mesmo nome não pode ser declarado duas vezes no mesmo escopo.

Na geração BIP, parâmetros e variáveis locais recebem nomes de memória associados aos seus respectivos escopos.

## Sistema de tipos

Os tipos suportados semanticamente são:

- `INTEIRO`;
- `FLUTUANTE`;
- `TEXTO`;
- `LOGICO`;
- `CARACTERE`.

Também existem internamente os tipos:

- `VOID`;
- `UNKNOWN`.

O sistema de tipos verifica operações aritméticas, relacionais e lógicas, além da compatibilidade das atribuições, dos argumentos e dos retornos.

Conversões potencialmente perigosas podem produzir avisos semânticos sem impedir a análise.

O suporte semântico a um tipo não significa que esse tipo possua representação na geração de Assembly BIP.

## Geração de código BIP

### M2.2 — Geração de Código I

Contempla:

- declarações de variáveis e vetores;
- seção `.data`;
- entrada e saída de dados;
- atribuições;
- soma e subtração;
- operações bit a bit;
- manipulação de elementos de vetores;
- exibição do Assembly na IDE.

### M3.1 — Geração de Código II

Contempla:

- operações relacionais;
- operações lógicas em condições;
- condicionais simples e compostos;
- laços pré-testados;
- laços pós-testados;
- laços com variável de controle;
- estruturas de controle aninhadas;
- geração determinística de rótulos.

### M3.2 — Geração de Código III

Contempla:

- definição de procedimentos e funções;
- rótulos associados às sub-rotinas;
- instruções `CALL` e `RETURN`;
- passagem de parâmetros por cópia;
- validação de assinaturas;
- retorno de funções no acumulador;
- chamadas utilizadas em expressões e atribuições;
- preservação de temporários durante chamadas;
- mensagens de erro semântico e de geração.

### Organização do Assembly

O Assembly utiliza as seções `.data` e `.text`.

As sub-rotinas são identificadas por rótulos, como `_DOBRO`.

Quando existem sub-rotinas, o programa inicia com um desvio para `_PRINCIPAL`, evitando executar acidentalmente o corpo das rotinas.

O programa principal termina com `HLT 0`.

As sub-rotinas terminam com `RETURN 0`.

### Passagem de parâmetros por cópia

Cada parâmetro formal possui uma célula de memória independente.

Antes de executar uma chamada:

1. Os argumentos são avaliados da esquerda para a direita.
2. Seus resultados são armazenados em temporários.
3. Os valores são copiados para os parâmetros formais.
4. A instrução `CALL` é executada.

Alterações realizadas nos parâmetros dentro da rotina não são copiadas de volta para os argumentos originais.

### Retorno de funções

O comando `retorne` define a expressão de retorno da função.

O gerador avalia essa expressão, deixando seu resultado no acumulador (ACC).

A instrução `RETURN 0` devolve o controle à rotina chamadora, preservando o valor retornado no acumulador.

Esse valor pode ser utilizado diretamente em uma atribuição ou participar de uma expressão maior.

Exemplo:

```text
programa exemplo

funcao inteiro dobro(inteiro x)
inicio
retorne x mais x;
fimfuncao

inicio
inteiro a;
a recebe dobro(3) mais 1;
mostre(a);
fim
```

Saída esperada:

```text
7
```

Assembly esperado para esse exemplo:

```asm
.data
DOBRO_x: 0
a: 0
temp1: 0
.text
    JMP _PRINCIPAL
_DOBRO:
    LD DOBRO_x
    ADD DOBRO_x
    RETURN 0
_PRINCIPAL:
    LDI 3
    STO temp1
    LD temp1
    STO DOBRO_x
    CALL _DOBRO
    ADDI 1
    STO a
    LD a
    STO $out_port
    HLT 0
```

### Preservação de estado

Uma chamada de função pode modificar o acumulador e os temporários utilizados pela rotina chamada.

Para impedir a sobrescrita de operandos pendentes, os temporários são associados ao programa principal ou à sub-rotina proprietária.

Resultados de argumentos e operandos externos permanecem armazenados enquanto outras expressões são avaliadas.

Exemplos de expressões suportadas:

```text
a recebe dobro(3) mais dobro(4);
a recebe dobro(dobro(3));
a recebe 20 menos dobro(3);
```

Chamadas de funções também podem ser utilizadas como argumentos de outras funções ou procedimentos.

### Limitações da geração BIP

O gerador BIP trabalha com um subconjunto da linguagem reconhecida semanticamente.

As principais limitações são:

- variáveis e vetores inteiros;
- parâmetros escalares inteiros;
- funções com retorno inteiro;
- passagem de parâmetros exclusivamente por cópia;
- passagem integral de vetores não suportada;
- multiplicação, divisão e resto não suportados;
- deslocamentos bit a bit com quantidade dinâmica não suportados;
- ausência de suporte à recursão;
- ausência de suporte a retornos antecipados.

Chamadas aninhadas como argumentos são permitidas porque cada chamada interna termina antes de a chamada externa começar.

Exemplo:

```text
a recebe dobro(dobro(3));
```

Chamadas entre rotinas distintas são permitidas. Os parâmetros e temporários
possuem armazenamento separado por rotina; a recursão continua não suportada
porque esses valores são estáticos. A pilha de retorno do BIP IV aceita
múltiplos CALL ativos (validado no Bipide 3.0 com chamadas aninhadas); os
materiais consultados não especificam uma profundidade máxima, portanto o
projeto não declara um limite numérico de chamadas.

Essa restrição preserva o modelo adotado nas etapas anteriores, sem pressupor uma capacidade de pilha de retorno não validada no Bipide.

O gerador utiliza armazenamento estático e não implementa uma pilha dinâmica de dados.

Também são respeitados os limites de memória, instruções e operandos da arquitetura.

Literais carregados por `LDI` devem estar na faixa de -1024 a 1023.

## Diagnósticos

A compilação diferencia erros:

- léxicos;
- sintáticos;
- semânticos;
- de geração de código.

Exemplos de diagnósticos semânticos:

```text
A funcao 'soma' esperava 2 parametros, mas recebeu 3.

O argumento 1 da funcao 'dobro' possui tipo incompativel:
esperado INTEIRO, recebido TEXTO.

Sub-rotina 'calcular' nao foi declarada.

Procedimento 'mostrar' nao pode participar de uma expressao.
```

Operações válidas semanticamente, mas sem representação na arquitetura BIP, produzem erros de geração.

Nenhum erro de geração deve resultar na publicação de Assembly parcial.

## Estrutura do projeto

    gals/
    ├── lexical/
    │   └── analisador-lexico.gals
    │
    └── syntatic/
        └── analisador-sintatico-v2.0.3.vgls

    generated/
    └── webgals/
        ├── AnalysisError.h
        ├── Constants.cpp
        ├── Constants.h
        ├── LexicalError.h
        ├── Lexico.cpp
        ├── Lexico.h
        ├── SemanticError.h
        ├── Semantico.cpp
        ├── Semantico.h
        ├── Sintatico.cpp
        ├── Sintatico.h
        ├── SyntacticError.h
        └── Token.h

    src/
    ├── compiler/
    │   ├── AnalysisResult.h
    │   ├── CompilerService.cpp
    │   ├── CompilerService.h
    │   │
    │   ├── codegen/
    │   │   ├── BipCodeGenerator.cpp
    │   │   ├── BipCodeGenerator.h
    │   │   ├── BipEmitter.cpp
    │   │   ├── BipIr.h
    │   │   └── BipIrBuilder.cpp
    │   │
    │   └── semantic/
    │       ├── DeclarationProcessor.cpp
    │       ├── DeclarationProcessor.h
    │       ├── Scope.cpp
    │       ├── Scope.h
    │       ├── ScopeManager.cpp
    │       ├── ScopeManager.h
    │       ├── SemanticTable.cpp
    │       ├── SemanticTable.h
    │       ├── SemanticTypes.h
    │       ├── Symbol.cpp
    │       └── Symbol.h
    │
    ├── ui/
    │   ├── MainWindow.cpp
    │   ├── MainWindow.h
    │   └── MainWindow.ui
    │
    └── main.cpp

    tests/
    ├── BipCodeGeneratorTest.cpp
    ├── BipIdeIntegrationTest.cpp
    ├── BipM31Test.cpp
    ├── BipM32Test.cpp
    ├── CompilerServiceSmokeTest.cpp
    ├── ScopeManagerTest.cpp
    ├── SemanticIntegrationTest.cpp
    ├── SemanticM32IntegrationTest.cpp
    └── TypeSystemTest.cpp

## Organização das camadas

### `gals`

Contém os projetos utilizados no WebGALS.

O arquivo utilizado para a versão sintática e semântica atual é:

    gals/syntatic/analisador-sintatico-v2.0.3.vgls

Esse projeto contém a gramática e as ações semânticas utilizadas para gerar o analisador integrado à aplicação.

### `generated/webgals`

Contém as classes produzidas a partir do projeto WebGALS.

Os arquivos `Semantico.cpp` e `Semantico.h` contêm a implementação das ações semânticas.

Uma nova geração pelo WebGALS deve ser feita com cuidado para que a implementação semântica existente não seja perdida.

### `src/compiler`

Contém a camada responsável por integrar a aplicação aos analisadores.

Os principais componentes são:

- `CompilerService`: coordena as análises e a geração de código;
- `AnalysisResult`: transporta resultado, erros, avisos, tabela de símbolos e Assembly.

### `src/compiler/codegen`

Contém a geração de Assembly para a arquitetura BIP.

Principais componentes:

- `BipIr.h`: define a representação intermediária;
- `BipIrBuilder`: constrói o IR utilizando os tokens e o resultado semântico;
- `BipEmitter`: emite as seções de dados e texto, instruções, rótulos, chamadas e retornos;
- `BipCodeGenerator`: coordena a geração e devolve diagnósticos de operações não suportadas.

As chamadas como valores são representadas por `Operation::FunctionCall`.

Chamadas utilizadas como comandos são representadas por `StatementKind::Call`.

Uma função possui uma expressão de retorno armazenada em `Routine::returnExpression`.

### `src/compiler/semantic`

Contém a infraestrutura semântica da aplicação.

Principais componentes:

- `Symbol`: representa um identificador;
- `Scope`: representa um escopo;
- `ScopeManager`: gerencia a árvore de escopos e visibilidade;
- `DeclarationProcessor`: processa declarações produzidas pelas ações semânticas;
- `SemanticTable`: implementa as regras de compatibilidade de tipos;
- `SemanticTypes`: define os tipos e modalidades utilizados pela análise.

### `src/ui`

Contém a interface gráfica desenvolvida com Qt Widgets.

A `MainWindow` é responsável por:

- obter o código-fonte;
- executar o `CompilerService`;
- exibir mensagens;
- exibir a tabela de símbolos;
- exibir o Assembly BIP gerado.

## Testes

O projeto possui testes para diferentes partes do compilador.

### CompilerServiceSmokeTest

Exercita o fluxo geral do compilador com programas válidos e inválidos.

### ScopeManagerTest

Valida:

- escopo global;
- escopos de funções;
- escopos internos;
- visibilidade;
- sombreamento;
- unicidade;
- prevenção de vazamento entre escopos.

### TypeSystemTest

Valida:

- operações entre tipos;
- operações incompatíveis;
- conversões;
- atribuições;
- operadores unários;
- expressões compostas;
- condições lógicas.

### SemanticIntegrationTest

Valida a integração dos requisitos da M2.1, incluindo declarações, unicidade, escopos, inicialização, utilização, vetores, parâmetros, funções, expressões e atribuições.

### BipCodeGeneratorTest

Valida a geração BIP da M2.2, incluindo declarações, vetores, entrada e saída, atribuições, expressões aritméticas e operações bit a bit.

### BipIdeIntegrationTest

Valida a integração do gerador BIP com o `CompilerService`.

Também verifica que erros léxicos, sintáticos, semânticos ou de geração não reutilizem Assembly anterior.

### BipM31Test

Valida os requisitos da M3.1:

- operações relacionais e lógicas;
- condicionais simples e compostos;
- laços `enquanto`, `faca/ate` e `para`;
- estruturas de controle aninhadas;
- geração determinística de rótulos;
- prevenção de colisões entre rótulos, variáveis e temporários.

### SemanticM32IntegrationTest

Valida as verificações semânticas da M3.2:

- quantidade de argumentos;
- ordem dos parâmetros;
- compatibilidade de tipos;
- existência de sub-rotinas;
- funções utilizadas como valores;
- chamadas aninhadas;
- retornos e mensagens de diagnóstico.

### BipM32Test

Exercita a geração de código da M3.2, incluindo:

- procedimentos com e sem parâmetros;
- funções com e sem parâmetros;
- passagem de parâmetros por cópia;
- retorno de literais, variáveis e expressões;
- retorno utilizado em atribuições;
- retorno utilizado em expressões compostas;
- chamadas repetidas;
- chamadas aninhadas como argumentos;
- preservação da ordem de avaliação;
- preservação de temporários;
- funções em condições e laços;
- funções utilizadas com vetores;
- erros semânticos e de geração;
- prevenção de Assembly residual;
- limites da arquitetura;
- regressões das etapas anteriores.

O teste possui um simulador simplificado de instruções BIP, permitindo comparar os valores de saída produzidos pelo Assembly com os resultados esperados.

O simulador de testes não substitui a validação no Bipide 3.0.

## Build

O projeto utiliza:

- C++17;
- CMake;
- Qt 5 ou Qt 6 Widgets.

O `CMakeLists.txt` cria:

- a biblioteca `compiler_core`;
- o executável gráfico `compiler`;
- os executáveis de testes quando `BUILD_TESTING` está habilitado.

### Configuração

Com o Qt e o compilador C++ previamente configurados:

```bash
cmake -S . -B build -DBUILD_TESTING=ON
```

### Compilação

```bash
cmake --build build --config Debug
```

### Execução dos testes

```bash
ctest --test-dir build -C Debug --output-on-failure
```

Para executar somente os testes específicos da M3.2:

```bash
ctest --test-dir build -C Debug -R "semantic_m32_integration_test|bip_m32_test" --output-on-failure
```

A aprovação dos testes deve ser confirmada no ambiente utilizado para a entrega.

## Execução no Bipide 3.0

1. Abra a IDE do compilador.
2. Insira um programa válido no editor.
3. Execute a compilação.
4. Verifique os diagnósticos.
5. Copie o Assembly apresentado na área de código gerado.
6. Salve o conteúdo em um arquivo com extensão `.as`.
7. Abra o arquivo no Bipide 3.0.
8. Utilize a arquitetura com suporte às instruções BIP IV.
9. Execute o programa.
10. Confira os valores de saída e o comportamento do acumulador.

A extensão `.as` deve ser utilizada para Assembly.

A extensão `.bip` é destinada a programas Portugol e pode fazer o Bipide interpretar incorretamente as diretivas `.data` e `.text`.

## Tecnologias utilizadas

- C++
- CMake
- Qt Widgets
- WebGALS
- Analisador Sintático SLR
- CTest
- Bipide 3.0

## Instituição

**Universidade do Vale do Itajaí – UNIVALI**

**Curso:** Ciência da Computação  
**Disciplina:** Compiladores  
**Campus:** Itajaí

## Autores

**João Victor da Silva**  
**Pedro Henrique de Paula Cordeiro**
