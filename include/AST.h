#pragma once

#include "Lexer.h"
#include <memory>
#include <vector>
#include <string>

struct Expr { virtual ~Expr() = default; };
struct Stmt { virtual ~Stmt() = default; };

// --- EXPRESSIONS ---
struct LiteralExpr : public Expr {
    Token value;
    LiteralExpr(Token val) : value(val) {}
};

struct BinaryExpr : public Expr {
    std::unique_ptr<Expr> left;
    Token op;
    std::unique_ptr<Expr> right;
    
    BinaryExpr(std::unique_ptr<Expr> l, Token o, std::unique_ptr<Expr> r)
        : left(std::move(l)), op(o), right(std::move(r)) {}
};

struct VariableExpr : public Expr {
    Token name;
    VariableExpr(Token n) : name(n) {}
};

struct InputExpr : public Expr {
    Token keyword;
    InputExpr(Token kw) : keyword(kw) {}
};

// --- NEW: FFI Call Expression ---
struct CallExpr : public Expr {
    std::unique_ptr<Expr> callee;                 // E.g., the name 'clock'
    std::vector<std::unique_ptr<Expr>> arguments; // What goes in the parentheses
    
    CallExpr(std::unique_ptr<Expr> c, std::vector<std::unique_ptr<Expr>> args)
        : callee(std::move(c)), arguments(std::move(args)) {}
};

// --- STATEMENTS ---
struct PrintStmt : public Stmt {
    std::unique_ptr<Expr> expression;
    PrintStmt(std::unique_ptr<Expr> expr) : expression(std::move(expr)) {}
};

struct LetStmt : public Stmt {
    Token name;
    std::unique_ptr<Expr> initializer;
    
    LetStmt(Token n, std::unique_ptr<Expr> init) 
        : name(n), initializer(std::move(init)) {}
};

struct BlockStmt : public Stmt {
    std::vector<std::unique_ptr<Stmt>> statements;
    BlockStmt(std::vector<std::unique_ptr<Stmt>> stmts) : statements(std::move(stmts)) {}
};

struct IfStmt : public Stmt {
    std::unique_ptr<Expr> condition;
    std::unique_ptr<Stmt> thenBranch;
    std::unique_ptr<Stmt> elseBranch;
    
    IfStmt(std::unique_ptr<Expr> cond, std::unique_ptr<Stmt> thenB, std::unique_ptr<Stmt> elseB) 
        : condition(std::move(cond)), thenBranch(std::move(thenB)), elseBranch(std::move(elseB)) {}
};

struct WhileStmt : public Stmt {
    std::unique_ptr<Expr> condition;
    std::unique_ptr<Stmt> body;
    WhileStmt(std::unique_ptr<Expr> cond, std::unique_ptr<Stmt> b)
        : condition(std::move(cond)), body(std::move(b)) {}
};