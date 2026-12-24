#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>
#include <format>

//Tokenize
enum class token_t :uint32_t {
    UNKNOWN = 0,
    END_OF_FILE = 1,

    ID = 100,

    TYPE_VOID = 200,
    TYPE_BOOL = 210,
    TYPE_CHAR = 220,
    TYPE_INT = 230,
    TYPE_STRING = 240,

    CONST_BOOL   = 300,
    TRUE         = 301,
    FALSE        = 302,
    CONST_CHAR   = 320,
    CONST_INT    = 330,  
    CONST_STRING = 340,

    IF         = 400, 
    ELSE       = 410,
    FOR        = 420, 
    WHILE      = 430, 
    RETURN     = 440,
    ASSIGN     = 450,
    ASM        = 490,

    LEFT_PAREN    = 500,
    RIGHT_PAREN   = 501,
    LEFT_BRACE    = 510,
    RIGHT_BRACE   = 511,
    LEFT_BRACKET  = 520,
    RIGHT_BRACKET = 521,

    SEMICOLON     = 530,
    COMMA         = 540,
                          //prefix 0, infix  1, postfix 2 
    PLUS          = 600, 
    MINUS         = 610, 
    STAR          = 620, 
    DIV           = 630,
    MOD           = 640,
    INC           = 650,
    DEC           = 660,
    AMP           = 670, 
    BIT_OR        = 680,
    BIT_XOR       = 690,
    BIT_NOT       = 700,
    LEFT_SHIFT    = 710,
    RIGHT_SHIFT   = 720, 
    LOGICAL_AND   = 730,
    LOGICAL_OR    = 740,
    LOGICAL_NOT   = 750,
    EQU           = 760,
    NEQ           = 770,
    LEQ           = 780,
    GEQ           = 790,
    LSS           = 800,
    GTR           = 810
};

struct token {
    token_t type = token_t::UNKNOWN;
    int int_val;
    char char_val;
    bool bool_val;
    std::string str_val;
    uint32_t line_number;
};

std::string source_code;
size_t char_index = 0;
size_t token_index = 0;

std::vector<token> tokens;

int next_char() {
    return char_index < source_code.size() ? source_code[char_index++] : -1;
}

int peek_char() {
    return char_index < source_code.size() ? source_code[char_index] : -1;
}

bool is_valid_string_char(char c) {
    return c == '.' || c == '!' || c == '?' || c == ' ' || 
           (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c < '9');
}

bool is_valid_word_char(char c) {
    return (c == '_') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c < '9');
}

void tokenize() {
    if (source_code.empty()) {
        std::cerr << "Empty program\n";
        exit(-1);
    }

    uint32_t line_number = 1;

    while (peek_char() > 0) {
        switch (peek_char()) {
        case ' ':
        case '\t': {
            next_char();
            break;
        }      
        case '\n': {
            next_char();
            line_number++;
            break;
        }           
        case '{': next_char(); tokens.push_back({ .type = token_t::LEFT_BRACE   , .line_number = line_number}); break;
        case '}': next_char(); tokens.push_back({ .type = token_t::RIGHT_BRACE  , .line_number = line_number}); break;
        case '(': next_char(); tokens.push_back({ .type = token_t::LEFT_PAREN   , .line_number = line_number}); break;
        case ')': next_char(); tokens.push_back({ .type = token_t::RIGHT_PAREN  , .line_number = line_number}); break;
        case '[': next_char(); tokens.push_back({ .type = token_t::LEFT_BRACKET , .line_number = line_number}); break;
        case ']': next_char(); tokens.push_back({ .type = token_t::RIGHT_BRACKET, .line_number = line_number}); break;
        case ';': next_char(); tokens.push_back({ .type = token_t::SEMICOLON    , .line_number = line_number}); break;
        case ',': next_char(); tokens.push_back({ .type = token_t::COMMA        , .line_number = line_number}); break;
        case '*': next_char(); tokens.push_back({ .type = token_t::STAR         , .line_number = line_number}); break;
        case '%': next_char(); tokens.push_back({ .type = token_t::MOD          , .line_number = line_number}); break;
        case '^': next_char(); tokens.push_back({ .type = token_t::BIT_XOR      , .line_number = line_number}); break;
        case '~': next_char(); tokens.push_back({ .type = token_t::BIT_NOT      , .line_number = line_number}); break;
        case '=': {
            next_char(); tokens.push_back({ .type = token_t::ASSIGN,.line_number = line_number });
            if (peek_char() == '=') {next_char(); tokens.back().type = token_t::EQU; }
            break;
        }
        case '!': {
            next_char();  tokens.push_back({ .type = token_t::LOGICAL_NOT, .line_number = line_number });
            if (peek_char() == '=') { next_char(); tokens.back().type = token_t::NEQ; }
            break;
        }
        case '&': {
            next_char(); tokens.push_back({ .type = token_t::AMP, .line_number = line_number });
            if (peek_char() == '&') {next_char(); tokens.back().type = token_t::LOGICAL_AND; }
            break;
        }
        case '|': {
            next_char(); tokens.push_back({ .type = token_t::BIT_OR, .line_number = line_number });
            if (peek_char() == '|') {next_char();  tokens.back().type = token_t::LOGICAL_OR;}
            break;
        }
        case '+': {
            next_char(); tokens.push_back({ .type = token_t::PLUS, .line_number = line_number });
            if (peek_char() == '+') { next_char(); tokens.back().type = token_t::INC; }
            break;
        }
        case '-': {
            next_char(); tokens.push_back({ .type = token_t::MINUS, .line_number = line_number });
            if (peek_char() == '-') {next_char(); tokens.back().type = token_t::DEC;}
            break;
        }
        case '<': {
            next_char(); tokens.push_back({ .type = token_t::LSS, .line_number = line_number });
            if (peek_char() == '<') {
                next_char(); tokens.back().type = token_t::LEFT_SHIFT;
            } else if (peek_char() == '=') {
                next_char(); tokens.back().type = token_t::LEQ;
            }
            break;
        }
        case '>': {
            next_char(); tokens.push_back({ .type = token_t::GTR, .line_number = line_number });
            if (peek_char() == '>') {
                next_char(); tokens.back().type = token_t::RIGHT_SHIFT;
            }
            else if (peek_char() == '=') {
                next_char(); tokens.back().type = token_t::GEQ;
            }
            break;
        }
        case 39: {
            next_char();
            char c = next_char();
            if (is_valid_string_char(c) && peek_char() == 39){
                tokens.push_back({ .type = token_t::CONST_CHAR, .char_val = c , .line_number = line_number });
            }else {
                //not a char, error
                std::cerr << "Not a valid char\n";
                exit(-1);
            }
            break;
        }
        case 34: {
            next_char();
            std::string str;
            while (peek_char() != 34) {
                str += next_char();
                if (peek_char() == -1) {
                    std::cerr << "Invalid string\n";
                    exit(-1);
                }
            }
            next_char();
            tokens.push_back({ .type = token_t::CONST_STRING, .str_val = str , .line_number = line_number });
            break;
        }
        default: {
            if (peek_char() >= '0' && peek_char() <= '9') {
                //Numerical constant
                int int_val = 0;
                while (peek_char() >= '0' && peek_char() <= '9') {
                    int_val = int_val * 10 + (next_char() - '0');
                }
                tokens.push_back({ .type = token_t::CONST_INT, .int_val = int_val, .line_number = line_number });
            }
            else {
                //Word
                std::string word;
                while (is_valid_word_char(peek_char())){
                    word += next_char();
                }
                if      (word == "char")   tokens.push_back({ .type = token_t::TYPE_CHAR , .line_number = line_number});
                else if (word == "int")    tokens.push_back({ .type = token_t::TYPE_INT  , .line_number = line_number});
                else if (word == "void")   tokens.push_back({ .type = token_t::TYPE_VOID , .line_number = line_number});
                else if (word == "if")     tokens.push_back({ .type = token_t::IF        , .line_number = line_number});
                else if (word == "else")   tokens.push_back({ .type = token_t::ELSE      , .line_number = line_number});
                else if (word == "while")  tokens.push_back({ .type = token_t::WHILE     , .line_number = line_number});
                else if (word == "for")    tokens.push_back({ .type = token_t::FOR       , .line_number = line_number});
                else if (word == "return") tokens.push_back({ .type = token_t::RETURN    , .line_number = line_number});
                else if (word == "true")   tokens.push_back({ .type = token_t::CONST_BOOL, .bool_val = true, .line_number = line_number });
                else if (word == "false")  tokens.push_back({ .type = token_t::CONST_BOOL, .bool_val = false, .line_number = line_number });
                else if (word == "asm") {
                    if (next_char() != '{') {
                        std::cerr << "Expected open brace\n";
                        exit(-1);
                    }
                    std::string asm_str;
                    while (peek_char() != '}') {
                        char c = (char)next_char();
                        if (c == '\n') line_number++;
                        asm_str += c;
                    }
                    if (next_char() != '}') {
                        std::cerr << "Expected close brace\n";
                        exit(-1);
                    }
                    tokens.push_back({ .type = token_t::ASM, .str_val = asm_str, .line_number = line_number });
                }
                else { tokens.push_back({ .type = token_t::ID, .str_val = word, .line_number = line_number }); }
            }
        }
        }
    }
    tokens.push_back({ .type = token_t::END_OF_FILE, .line_number = line_number });
}

//Parse

enum class node_t : uint32_t {
    PROGRAM = 0,
    EMPTY_STMT = 1,

    IDENTIFIER = 100,

    TYPE_VOID = 200,
    TYPE_BOOL = 210,
    TYPE_CHAR = 220,
    TYPE_INT = 230,

    CONST_BOOL = 300,
    CONST_CHAR = 320,
    CONST_INT = 330,
    CONST_STRING = 340,

    IF              = 400,
    IF_ELSE         = 410,
    FOR             = 420,
    WHILE           = 430,
    RETURN          = 440,
    ASM             = 490,

    VARIABLE_DEC    = 450,
    ASSIGN          = 451,
    VARIABLE_DEF    = 452,
    
    FUNC_DEC        = 460,
    FUNC_DEF        = 470,
    STMT_BLOCK      = 480,
  
    POS     = 600, ADD = 601,
    NEG     = 610, SUB = 611,
    DEREF   = 620, MUL = 621,
    DIV     = 630,
    MOD     = 640,
    PRE_INC = 650, POST_INC = 652,
    PRE_DEC = 660, POST_DEC = 662,

    ADDR = 670, BIT_AND = 671,

    BIT_OR = 681,
    BIT_XOR = 691,
    BIT_NOT = 701,

    LEFT_SHIFT = 711,
    RIGHT_SHIFT = 721,
    LOGICAL_AND = 731,
    LOGICAL_OR  = 741,
    LOGICAL_NOT = 751,

    EQU = 761,
    NEQ = 771,
    LEQ = 781,
    GEQ = 791,
    LSS = 801,
    GTR = 811,

    FUNC_CALL = 822,
    ARRAY_INDEX = 832,
    ARRAY = 850,
};

struct node {
    node_t type = node_t::PROGRAM;   
    std::vector<node*> args;

    bool bool_val = false;
    char char_val = 0;
    int int_val = 0;
    std::string str_val;

    uint32_t line_number;
};

std::string node_to_str(const node* n) {
    std::stringstream ss;
    switch (n->type){
    case node_t::PROGRAM: return "PROGRAM";        

    case node_t::ASM: return std::format("ASM({})", n->str_val);

    case node_t::IDENTIFIER: return std::format("IDENTIFIER({})", n->str_val);

    case node_t::CONST_BOOL:     return std::format("BOOL({})",n->bool_val);
    case node_t::CONST_CHAR:     return std::format("CHAR({})", n->char_val);
    case node_t::CONST_INT:      return std::format("INT({})", n->int_val);
    case node_t::CONST_STRING:   return std::format("STRING({})", n->str_val);

    case node_t::TYPE_VOID: return std::format("TYPE_VOID{}", std::string("*", n->int_val));
    case node_t::TYPE_BOOL: return std::format("TYPE_BOOL{}", std::string("*", n->int_val));
    case node_t::TYPE_CHAR: return std::format("TYPE_CHAR{}", std::string("*", n->int_val));
    case node_t::TYPE_INT:  return std::format("TYPE_INT{}", std::string("*", n->int_val));

    case node_t::IF: return "IF";
    case node_t::IF_ELSE: return "IF_ELSE";
    case node_t::FOR: return "FOR";
    case node_t::WHILE: return "WHILE";
    case node_t::RETURN: return "RETURN";

    case node_t::VARIABLE_DEC: return std::format("VARIABLE_DECLARATION({})", n->str_val);
    case node_t::VARIABLE_DEF: return std::format("VARIABLE_DEFINITION({})", n->str_val);
    case node_t::ASSIGN: return "ASSIGN";

    case node_t::FUNC_DEC: return std::format("FUNCTION_DECLARATION({})", n->str_val);       
    case node_t::FUNC_DEF: return std::format("FUNCTION_DEFINITION({})", n->str_val);
    case node_t::FUNC_CALL: return "FUNCTION_CALL";

    case node_t::ARRAY_INDEX: return "INDEX";
    case node_t::ARRAY: return "ARRAY";

    case node_t::STMT_BLOCK: return "STATEMENT_BLOCK"; 

    case node_t::POS:         return "POS";
    case node_t::NEG:         return "NEG";
    case node_t::ADDR:        return "ADDR";
    case node_t::DEREF:       return "DEREF";
    case node_t::BIT_NOT:     return "BIT_NOT";
    case node_t::LOGICAL_NOT: return "NOT";
    case node_t::PRE_INC:     return "PRE_INC";
    case node_t::POST_INC:    return "POST_INC";
    case node_t::PRE_DEC:     return "PRE_DEC";
    case node_t::POST_DEC:    return "POST_DEC";

    case node_t::ADD:         return "ADD";
    case node_t::SUB:         return "SUB";
    case node_t::MUL:         return "MUL";
    case node_t::DIV:         return "DIV";
    case node_t::MOD:         return "MOD";
    case node_t::BIT_AND:     return "BIT_AND";
    case node_t::BIT_OR:      return "BIT_OR";
    case node_t::BIT_XOR:     return "BIT_XOR";
    case node_t::LEFT_SHIFT:  return "LEFT_SHIFT";
    case node_t::RIGHT_SHIFT: return "RIGHT_SHIFT";
    case node_t::LOGICAL_AND: return "AND";
    case node_t::LOGICAL_OR:  return "OR";
    case node_t::EQU:         return "EQU";     
    case node_t::NEQ:         return "NEQ";     
    case node_t::LEQ:         return "LEQ";     
    case node_t::GEQ:         return "GEQ";     
    case node_t::LSS:         return "LSS";     
    case node_t::GTR:         return "GTR";     

    default:
        return "UNNOWN";
    }
}

void print_ast(const node* n, const std::string& prefix, bool is_last, bool is_root) {
    if (!n) return;

    std::cout << prefix;
    if (!is_root) std::cout << "+---";
    std::cout << node_to_str(n) << "\n";

    std::string child_prefix = prefix;
    if (!is_root) child_prefix += (is_last ? "\t" : "|\t");

    for (size_t i = 0; i < n->args.size(); ++i) {
        bool is_last_child = (i == n->args.size() - 1);
        print_ast(n->args[i], child_prefix, is_last_child, false);
    }
}

void print_ast(const node* n) {
    print_ast(n, "", true, true);
}


int prefix_bp(token t) {
    switch (t.type) {
    case token_t::INC:
    case token_t::DEC:
    case token_t::PLUS:
    case token_t::MINUS:
    case token_t::LOGICAL_NOT:
    case token_t::BIT_NOT:
    case token_t::STAR:
    case token_t::AMP:
        return 24;
    default:
        return -1;
    }
}

int postfix_bp(token t) {
    switch (t.type) {
    case token_t::INC:
    case token_t::DEC:
    case token_t::LEFT_PAREN:
    case token_t::LEFT_BRACKET:
        return 26;
    default:
        return -1;
    }
}

bool infix_bp(token t, int& l_bp, int& r_bp) {
    switch (t.type) {
    case token_t::ASSIGN:
        l_bp = 3; r_bp = 2; return true;
    case token_t::LOGICAL_OR:
        l_bp = 4; r_bp = 5; return true;
    case token_t::LOGICAL_AND:
        l_bp = 6; r_bp = 7; return true;
    case token_t::BIT_OR:
        l_bp = 8; r_bp = 9; return true;
    case token_t::BIT_XOR:
        l_bp = 10; r_bp = 11; return true;
    case token_t::AMP:
        l_bp = 12; r_bp = 13; return true;
    case token_t::EQU:
    case token_t::NEQ:
        l_bp = 14; r_bp = 15; return true;
    case token_t::LSS:
    case token_t::LEQ:
    case token_t::GTR:
    case token_t::GEQ:
        l_bp = 16; r_bp = 17; return true;
    case token_t::LEFT_SHIFT:
    case token_t::RIGHT_SHIFT:
        l_bp = 18; r_bp = 19; return true;
    case token_t::PLUS:
    case token_t::MINUS:
        l_bp = 20; r_bp = 21; return true;
    case token_t::STAR:
    case token_t::DIV:
    case token_t::MOD:
        l_bp = 22; r_bp = 23; return true;
    default:
        return false;
    }
}

token next_token() {
    return tokens[token_index++];
}

token peek_token() {
    return tokens[token_index];
}

void raise_parse_error(const std::string& error_msg) {
    std::cerr << std::format("Parse Error : {} on line {}\n", error_msg, peek_token().line_number);
    exit(-1);
}

void raise_compile_error(const std::string& error_msg, uint32_t line_number) {
    std::cerr << std::format("Parse Error : {} on line {}\n", error_msg, line_number);
    exit(-1);
}

token expect_token(token_t type, std::string error_msg = "Unexpected token\n") {
    token next = next_token();
    if (next.type != type) raise_parse_error(error_msg);
    return next;
}

token peek_expect_token(token_t type, std::string error_msg = "Unexpected token\n") {
    token peek_next = peek_token();
    if (peek_next.type != type) raise_parse_error(error_msg);
    return peek_next;
}

node* parse_expr(int min_bp);

node* parse_stmt();

node* parse_primary() {
    token t = next_token();

    if (t.type==token_t::ID||t.type==token_t::CONST_INT||t.type==token_t::CONST_CHAR||
        t.type==token_t::CONST_BOOL||t.type==token_t::CONST_STRING)
    {
        node* n = new node;
        n->type = (node_t)((uint32_t(t.type)));
        switch (t.type) {
        case token_t::ID:
            n->str_val = t.str_val;
            break;
        case token_t::CONST_STRING:
            n->str_val = t.str_val;
            break;
        case token_t::CONST_INT:
            n->int_val = t.int_val;
            break;
        case token_t::CONST_CHAR:
            n->char_val = t.char_val;
            break;
        case token_t::CONST_BOOL:
            n->bool_val = t.bool_val;
        }
        return n;
    }
    else if (t.type == token_t::LEFT_PAREN) {
        node* inner_expr = parse_expr(0);
        expect_token(token_t::RIGHT_PAREN, "Expected ')' in expression");
        return inner_expr;
    }
    else if (t.type == token_t::LEFT_BRACE) {
        node* node_array = new node;
        node_array->type = node_t::ARRAY;
        while (peek_token().type != token_t::RIGHT_BRACE) {
            if (peek_token().type == token_t::END_OF_FILE) raise_parse_error("Expected '}' in array");
            node* node_array_elem = parse_expr(0);
            node_array->args.push_back(node_array_elem);
            if (peek_token().type == token_t::RIGHT_BRACE) continue;
            expect_token(token_t::COMMA);
        }
        expect_token(token_t::RIGHT_BRACE);
        return node_array;
    }

    int p_bp = prefix_bp(t);
    if (p_bp >= 0) {
        node* expr = new node;
        expr->type = (node_t)((uint32_t)t.type);   
        expr->args.push_back(parse_expr(p_bp));
        return expr;
    }

    raise_parse_error("Unexpected token in expression");
}

node* parse_expr(int min_bp) {
    node* lhs = parse_primary();

    for (;;) {
        token op = peek_token();

        int po_bp = postfix_bp(op);
        if (po_bp >= 0 && po_bp >= min_bp) {
            next_token();

            if (op.type == token_t::INC || op.type == token_t::DEC) {
                node* expr = new node;
                expr->type = (node_t)((uint32_t)op.type + 2);
                expr->args.push_back(lhs);
                lhs = expr;
                continue;
            }
            else if (op.type == token_t::LEFT_BRACKET) {
                node* expr = new node;
                expr->type = node_t::ARRAY_INDEX;
                expr->args.push_back(lhs);
                expr->args.push_back(parse_expr(0));
                if (peek_token().type != token_t::RIGHT_BRACKET) raise_parse_error("Expected ']' in array indexing");
                next_token();
                lhs = expr;
                continue;
            }
            else if (op.type == token_t::LEFT_PAREN) {
                node* expr = new node;
                expr->type = node_t::FUNC_CALL;
                expr->args.push_back(lhs);
                if (peek_token().type != token_t::RIGHT_PAREN) {
                    for (;;) {
                        node* arg = parse_expr(0);
                        expr->args.push_back(arg);
                        if (peek_token().type == token_t::COMMA) {
                            next_token();
                            continue;
                        }
                        break;
                    }
                }
                if (peek_token().type != token_t::RIGHT_PAREN) raise_parse_error("Expected ')' in function call");
                next_token();
                lhs = expr;
                continue;
            }
        }

        int l_bp, r_bp;
        if (!infix_bp(op, l_bp, r_bp) || l_bp < min_bp) {
            break;
        }
        next_token();
        node* expr = new node;
        expr->type = (node_t)((uint32_t)(op.type) + 1);
        expr->args.push_back(lhs);
        expr->args.push_back(parse_expr(r_bp));
        lhs = expr;
    }
    return lhs;
}

node* parse_if() {
    node* if_stmt = new node;
    if_stmt->type = node_t::IF;

    expect_token(token_t::IF);
    expect_token(token_t::LEFT_PAREN);
    if_stmt->args.push_back(parse_expr(0));
    expect_token(token_t::RIGHT_PAREN);
    if_stmt->args.push_back(parse_stmt());

    if (peek_token().type == token_t::ELSE) {
        next_token();
        if_stmt->type = node_t::IF_ELSE;
        if_stmt->args.push_back(parse_stmt());
    }

    return if_stmt;
}

node* parse_while() {
    node* while_stmt = new node;
    while_stmt->type = node_t::WHILE;
    
    expect_token(token_t::WHILE);
    expect_token(token_t::LEFT_PAREN);
    while_stmt->args.push_back(parse_expr(0));
    expect_token(token_t::RIGHT_PAREN);
    while_stmt->args.push_back(parse_stmt());

    return while_stmt;
}

node* parse_for() {
    node* for_stmt = new node;
    for_stmt->type = node_t::FOR;

    expect_token(token_t::FOR);
    expect_token(token_t::LEFT_PAREN);
    for_stmt->args.push_back(parse_expr(0));
    expect_token(token_t::SEMICOLON);
    for_stmt->args.push_back(parse_expr(0));
    expect_token(token_t::SEMICOLON);
    for_stmt->args.push_back(parse_expr(0));
    expect_token(token_t::RIGHT_PAREN);
    for_stmt->args.push_back(parse_stmt());

    return for_stmt;
}

node* parse_return() {
    node* return_stmt = new node;
    return_stmt->type = node_t::RETURN;

    expect_token(token_t::RETURN);
    return_stmt->args.push_back(parse_expr(0));
    expect_token(token_t::SEMICOLON, "Expected ';'");

    return return_stmt;
}

node* parse_block_stmt() {
    node* block_stmt = new node;
    block_stmt->type = node_t::STMT_BLOCK;

    expect_token(token_t::LEFT_BRACE);
    while (peek_token().type != token_t::RIGHT_BRACE) {
        if (peek_token().type == token_t::END_OF_FILE) raise_parse_error("Expected a '}'");
        block_stmt->args.push_back(parse_stmt());
    }
    expect_token(token_t::RIGHT_BRACE);

    return block_stmt;
}

node* parse_type() {
    token t = next_token();

    node* type_node = new node;
    type_node->line_number = t.line_number;

    token_t token_type = t.type;
    if (token_type == token_t::TYPE_VOID ||
        token_type == token_t::TYPE_BOOL ||
        token_type == token_t::TYPE_CHAR ||
        token_type == token_t::TYPE_INT) 
    {
        type_node->type = (node_t)((uint32_t)(token_type));

        //count pointer indirections using the int value of the node 
        while (peek_token().type == token_t::STAR) {
            expect_token(token_t::STAR);
            type_node->int_val++;
        }
    }
    else {
        std::cerr << "Invalid type\n";
        exit(-1);
    }
    
    return type_node;
}

node* parse_asm() {
    node* asm_node = new node;
    asm_node->type = node_t::ASM;

    asm_node->str_val = expect_token(token_t::ASM).str_val;
    expect_token(token_t::SEMICOLON);

    return asm_node;
}

node* parse_dec_or_def() {
    node* node_stmt = new node;

    node* type_node = parse_type();
    std::string name = expect_token(token_t::ID).str_val;

    std::vector<uint32_t> array_sizes;
    if (peek_token().type == token_t::LEFT_BRACKET) {
        //Array assign 
        do {
            expect_token(token_t::LEFT_BRACKET);
            node* size = parse_expr(0);
            if (size->type != node_t::CONST_INT) {
                std::cerr << "Expected const int for array size\n";
                exit(-1);
            }
            array_sizes.push_back(size->int_val);
            expect_token(token_t::RIGHT_BRACKET);
        } while (peek_token().type == token_t::LEFT_BRACKET);
    }

    if (peek_token().type == token_t::SEMICOLON) {
        //Variable Declaration
        node_stmt->type = node_t::VARIABLE_DEC;
        node_stmt->str_val = name;
        node_stmt->args.push_back(type_node);
        if (array_sizes.size() > 0) {
            for (int size : array_sizes) {
                node_stmt->args.push_back(new node{ .type = node_t::CONST_INT, .int_val = size });
            }
        }
        expect_token(token_t::SEMICOLON);
    }
    else if (peek_token().type == token_t::ASSIGN) {
        //Variable Definition
        expect_token(token_t::ASSIGN);
        node_stmt->type = node_t::VARIABLE_DEF;
        node_stmt->str_val = name;
        node_stmt->args.push_back(type_node);
        node_stmt->args.push_back(parse_expr(0));
        if (array_sizes.size() > 0) {
            for (int size : array_sizes) {
                node_stmt->args.push_back(new node{ .type = node_t::CONST_INT, .int_val = size });
            }
        }
        expect_token(token_t::SEMICOLON);
    }
    else if (peek_token().type == token_t::LEFT_PAREN) {
        //Function declaration
        node_stmt->type = node_t::FUNC_DEC;
        node_stmt->line_number = peek_token().line_number;
        node_stmt->args.push_back(type_node);
        node_stmt->str_val = name;

        expect_token(token_t::LEFT_PAREN);
        while (peek_token().type != token_t::RIGHT_PAREN) {
            if (peek_token().type == token_t::END_OF_FILE) raise_parse_error("Expected ')");
            //Read type
            node* type_node = parse_type();
            node* param_node = new node;
            param_node->type = node_t::IDENTIFIER;
            param_node->str_val = expect_token(token_t::ID).str_val;

            node_stmt->args.push_back(type_node);
            node_stmt->args.push_back(param_node);

            //Read comma
            if (peek_token().type == token_t::RIGHT_PAREN) continue;
            expect_token(token_t::COMMA);
        }
        expect_token(token_t::RIGHT_PAREN);

        if (peek_token().type == token_t::LEFT_BRACE) { 
            //Function defintion
            node_stmt->type = node_t::FUNC_DEF;
            node_stmt->args.push_back(parse_block_stmt());
        }
        else {//Closing function declaration
            expect_token(token_t::SEMICOLON);
        }
    }

    return node_stmt;
}

node* parse_stmt() {
    node* node_stmt = nullptr;
    uint32_t line_number = peek_token().line_number;

    switch (peek_token().type) 
    {
    case token_t::SEMICOLON: {
        next_token();
        node_stmt = new node;
        node_stmt->type = node_t::EMPTY_STMT;
        break;
    }

    //Declaration or Definition of Function or Variable
    case token_t::TYPE_VOID:
    case token_t::TYPE_BOOL:
    case token_t::TYPE_CHAR:
    case token_t::TYPE_INT:   node_stmt = parse_dec_or_def(); break;
     
    case token_t::IF:         node_stmt = parse_if();         break;
    case token_t::WHILE:      node_stmt = parse_while();      break;
    case token_t::FOR:        node_stmt = parse_for();        break;
    case token_t::RETURN:     node_stmt = parse_return();     break;
    case token_t::ASM:        node_stmt = parse_asm();        break;
    case token_t::LEFT_BRACE: node_stmt = parse_block_stmt(); break;

    default: {
        node_stmt = parse_expr(0);
        expect_token(token_t::SEMICOLON);
        break;
    }
    }

    node_stmt->line_number = line_number;
    return node_stmt;
}

node* parse_program() {
    node* program_node = new node;
    program_node->type = node_t::PROGRAM;
    while (peek_token().type != token_t::END_OF_FILE) {
        program_node->args.push_back(parse_stmt());
    }
    return program_node;
}

void assemble(const node* ast) {
    if (ast->type != node_t::PROGRAM) raise_compile_error("Not the start of a program AST",ast->line_number);
    //go through each statement and expression and convert to asm
    for (const node* n : ast->args) {
        switch (n->type) {
        case node_t::VARIABLE_DEC: break;
        case node_t::VARIABLE_DEF: break;
        case node_t::FUNC_DEC: break;
        case node_t::FUNC_DEF: break;
        default:
            raise_compile_error("Unexpected statement", n->line_number);
        }
    }
}


void compile(const std::string& filename) {
    std::ifstream source_file(filename);

    if (!source_file.is_open()) {
        std::cerr << "Failed to open file.\n";
        exit(-1);
    }

    std::stringstream buffer;
    buffer << source_file.rdbuf();
    source_code = buffer.str();

    tokenize();
    node* ast = parse_program();
    print_ast(ast);
    assemble(ast);
}

int main()
{
    compile("test.c");
}