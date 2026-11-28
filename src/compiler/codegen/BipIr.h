#ifndef BIP_IR_H
#define BIP_IR_H

#include "AnalysisResult.h"

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace bip
{

enum class Operation
{
    Literal,
    BooleanLiteral,
    Variable,
    VectorElement,

    Add,
    Subtract,
    BitwiseAnd,
    BitwiseOr,
    BitwiseXor,
    BitwiseNot,
    Negate,
    ShiftLeft,
    ShiftRight,

    Equal,
    NotEqual,
    Greater,
    Less,
    GreaterEqual,
    LessEqual,

    LogicalAnd,
    LogicalOr,
    LogicalNot,

    // M3.2: chamada de funcao utilizada como valor.
    FunctionCall
};

struct Expression;

using ExpressionPtr =
    std::shared_ptr<const Expression>;

struct Expression
{
    Operation operation = Operation::Literal;

    int value = 0;
    std::string name;

    ExpressionPtr left;
    ExpressionPtr right;
    ExpressionPtr index;

    // Argumentos de uma chamada de funcao.
    std::vector<ExpressionPtr> arguments;
    int position = -1;
};

struct Declaration
{
    std::string name;
    std::size_t size = 1;
    bool isVector = false;
};

enum class StatementKind
{
    Assignment,
    Input,
    Output,
    Conditional,
    While,
    RepeatUntil,
    For,
    Call
};

struct Statement
{
    StatementKind kind = StatementKind::Assignment;

    std::string destination;
    ExpressionPtr destinationIndex;
    ExpressionPtr expression;

    // Usado exclusivamente por comandos condicionais.
    std::vector<Statement> thenStatements;
    std::vector<Statement> elseStatements;
    bool hasElse = false;

    // Corpo dos lacos de repeticao.
    std::vector<Statement> loopStatements;

    // Operacoes do cabecalho do laco para.
    std::vector<Statement> initializationStatements;
    std::vector<Statement> postStatements;

    // Chamada de sub-rotina utilizada como comando.
    std::string routineName;
    std::vector<ExpressionPtr> arguments;
    int position = -1;
};

// Parametro formal associado a uma celula de memoria.
struct FormalParameter
{
    std::string name;
    std::string assemblyName;
    std::string type;
    std::string scope;

    std::size_t position = 0;
};

// Definicao de uma sub-rotina.
struct Routine
{
    std::string name;
    std::string label;
    std::string scope;

    std::vector<FormalParameter> parameters;
    std::vector<Statement> statements;

    int position = -1;

    // Procedimentos possuem tipo void e retorno nulo.
    // Funcoes possuem uma expressao de retorno obrigatoria.
    std::string returnType = "void";
    ExpressionPtr returnExpression;
};

struct Program
{
    std::vector<Declaration> declarations;
    std::vector<Statement> statements;

    // Identificadores originais reservados para impedir
    // conflitos entre nomes de usuario e rotulos internos.
    std::vector<std::string> reservedNames;

    // Rotinas na ordem de declaracao.
    std::vector<Routine> routines;
};

class CodegenError : public std::runtime_error
{
public:
    explicit CodegenError(
        const std::string &message,
        int position = -1
        )
        : std::runtime_error(message),
        position_(position)
    {
    }

    int position() const noexcept
    {
        return position_;
    }

private:
    int position_;
};

class BipIrBuilder
{
public:
    Program build(
        const std::string &source,
        const AnalysisResult &analysis
        ) const;
};

class BipEmitter
{
public:
    std::string emit(
        const Program &program
        ) const;
};

}

#endif