#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>
#include <format>
#include <unordered_map>
#include <functional>
#include <unordered_set>

//Tokenize
enum class token_t :uint32_t {
    UNKNOWN = 0,
    END_OF_FILE = 1,

    ID = 100,

    TYPE_VOID = 200,
    TYPE_BOOL = 210,
    TYPE_UINT8 = 220,
    TYPE_INT8 = 230,
    TYPE_STRING = 240,

    CONST_BOOL   = 300,
    TRUE         = 301,
    FALSE        = 302,
    CONST_UINT8   = 320,
    CONST_INT8    = 330,  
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

    union {
        uint8_t byte_val = 0;
        int8_t int8_val;
        uint8_t uint8_val;
        bool bool_val;
    };

    std::string str_val;
    uint32_t line_number;
};

size_t token_index = 0;
std::vector<token> tokens;

bool is_valid_string_char(char c) {
    return c == '.' || c == '!' || c == '?' || c == ' ' || 
           (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c < '9');
}

bool is_valid_word_char(char c) {
    return (c == '_') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c < '9');
}

void tokenize(const std::string& source_code) {
    if (source_code.empty()) {
        std::cerr << "Empty program\n";
        exit(-1);
    }

    uint32_t char_index = 0;
    uint32_t line_number = 1;

    std::function<int(void)> next_char = [&char_index, &source_code]() {
        return char_index < source_code.size() ? source_code[char_index++] : -1;
    };

    std::function<int(void)> peek_char = [&char_index, &source_code]() {
        return char_index < source_code.size() ? source_code[char_index] : -1;
    };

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
            unsigned char c = next_char();
            if (is_valid_string_char(c) && peek_char() == 39){
                tokens.push_back(token{ .type = token_t::CONST_UINT8, .uint8_val = (unsigned char)c , .line_number = line_number });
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
                uint8_t uint_val = 0;
                while (peek_char() >= '0' && peek_char() <= '9') {
                    uint_val = uint_val * 10 + (next_char() - '0');
                }
                tokens.push_back({ .type = token_t::CONST_UINT8, .uint8_val = uint_val, .line_number = line_number });
            }
            else {
                //Word
                std::string word;
                while (is_valid_word_char(peek_char())){
                    word += next_char();
                }
                if      (word == "char")   tokens.push_back({ .type = token_t::TYPE_UINT8 , .line_number = line_number});
                else if (word == "uint8")  tokens.push_back({ .type = token_t::TYPE_UINT8  , .line_number = line_number });
                else if (word == "int")    tokens.push_back({ .type = token_t::TYPE_INT8  , .line_number = line_number});
                else if (word == "int8")   tokens.push_back({ .type = token_t::TYPE_INT8  , .line_number = line_number });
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
    TYPE_UINT8 = 220,
    TYPE_INT8 = 230,

    CONST_BOOL = 300,
    CONST_UINT8 = 320,
    CONST_INT8 = 330,
    CONST_STRING = 340,

    IF = 400,
    IF_ELSE = 410,
    FOR = 420,
    WHILE = 430,
    RETURN = 440,
    ASM = 490,

    VARIABLE_DEC = 450,
    ASSIGN = 451,
    VARIABLE_DEF = 452,

    FUNC_DEC = 460,
    FUNC_DEF = 470,
    STMT_BLOCK = 480,

    POS = 600, ADD = 601,
    NEG = 610, SUB = 611,
    DEREF = 620, MUL = 621,
    DIV = 630,
    MOD = 640,
    PRE_INC = 650, POST_INC = 652,
    PRE_DEC = 660, POST_DEC = 662,

    ADDR = 670, BIT_AND = 671,

    BIT_OR = 681,
    BIT_XOR = 691,
    BIT_NOT = 701,

    LEFT_SHIFT = 711,
    RIGHT_SHIFT = 721,
    LOGICAL_AND = 731,
    LOGICAL_OR = 741,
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
    ARRAY_DEC = 860,
    ARRAY_DEF = 870
};

struct node {
    node_t type = node_t::PROGRAM;   
    std::vector<node*> args;

    union {
        uint8_t byte_val = 0;
        int8_t  int8_val;
        uint8_t uint8_val;
        bool    bool_val;
    };

    std::string str_val;

    uint32_t line_number = 0;
};

std::string node_to_str(const node* n) {
    std::stringstream ss;
    switch (n->type){
    case node_t::PROGRAM: return "PROGRAM";        

    case node_t::ASM: return std::format("ASM({})", n->str_val);

    case node_t::IDENTIFIER: return std::format("IDENTIFIER({})", n->str_val);

    case node_t::CONST_BOOL:     return std::format("BOOL({})",n->bool_val);
    case node_t::CONST_UINT8:     return std::format("UINT8({})", n->uint8_val);
    case node_t::CONST_INT8:      return std::format("INT8({})", n->int8_val);
    case node_t::CONST_STRING:   return std::format("STRING({})", n->str_val);

    case node_t::TYPE_VOID: return std::format("TYPE_VOID{}", std::string("*", n->int8_val));
    case node_t::TYPE_BOOL: return std::format("TYPE_BOOL{}", std::string("*", n->int8_val));
    case node_t::TYPE_UINT8: return std::format("TYPE_UINT8{}", std::string("*", n->int8_val));
    case node_t::TYPE_INT8:  return std::format("TYPE_INT8{}", std::string("*", n->int8_val));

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
    case node_t::ARRAY_DEC: return "ARRAY_DEC";
    case node_t::ARRAY_DEF: return "ARRAY_DEF";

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

bool node_type_check(const node* node, const std::vector<node_t>& valid_types) {
    for (node_t type : valid_types)
        if (node->type != type) return false;
    return true;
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

void raise_compile_error(const std::string& error_msg, uint32_t line_number = 0) {
    if (line_number > 0)
        std::cerr << std::format("Parse Error : {} on line {}\n", error_msg, line_number);
    else
        std::cerr << std::format("Parse Error : {}\n", error_msg);  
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

    if (t.type==token_t::ID||t.type==token_t::CONST_INT8||t.type==token_t::CONST_UINT8||
        t.type==token_t::CONST_BOOL||t.type==token_t::CONST_STRING)
    {
        node* n = new node;
        n->type = (node_t)((uint32_t(t.type)));
        n->line_number = t.line_number;
        switch (t.type) {
        case token_t::ID:
            n->str_val = t.str_val;
            break;
        case token_t::CONST_STRING:
            n->str_val = t.str_val;
            break;
        case token_t::CONST_INT8:
            n->int8_val = t.int8_val;
            break;
        case token_t::CONST_UINT8:
            n->uint8_val = t.uint8_val;
            break;
        case token_t::CONST_BOOL:
            n->bool_val = t.bool_val;
        }
        return n;
    }
    else if (t.type == token_t::LEFT_PAREN) {
        node* inner_expr = parse_expr(0);
        inner_expr->line_number = t.line_number;
        expect_token(token_t::RIGHT_PAREN, "Expected ')' in expression");
        return inner_expr;
    }
    else if (t.type == token_t::LEFT_BRACE) {
        node* node_array = new node;
        node_array->type = node_t::ARRAY;
        node_array->line_number = t.line_number;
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
        expr->line_number = t.line_number;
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
                expr->line_number = op.line_number;
                expr->args.push_back(lhs);
                lhs = expr;
                continue;
            }
            else if (op.type == token_t::LEFT_BRACKET) {
                node* expr = new node;
                expr->type = node_t::ARRAY_INDEX;
                expr->line_number = op.line_number;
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
                expr->line_number = op.line_number;
                if (lhs->type != node_t::IDENTIFIER) raise_parse_error("Unable to call this object");
                expr->str_val = lhs->str_val;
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
        expr->line_number = op.line_number;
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
        token_type == token_t::TYPE_UINT8 ||
        token_type == token_t::TYPE_INT8) 
    {
        type_node->type = (node_t)((uint32_t)(token_type));

        //count pointer indirections using the int value of the node 
        while (peek_token().type == token_t::STAR) {
            expect_token(token_t::STAR);
            type_node->int8_val++;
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
    bool is_array = false;

    uint8_t array_size = 0;
    if (peek_token().type == token_t::LEFT_BRACKET) {
        //Array assign 
        is_array = true;
        expect_token(token_t::LEFT_BRACKET);
        node* size = parse_expr(0);
        if (!node_type_check(size, { node_t::CONST_UINT8 })) { 
            raise_parse_error("Array size must be a constant unsigned int");
        }
        array_size = size->uint8_val;
        expect_token(token_t::RIGHT_BRACKET);
    }
    
    if (peek_token().type == token_t::SEMICOLON && is_array) {
        //Array Declaration
        node_stmt->type = node_t::ARRAY_DEC;
        node_stmt->str_val = name;
        node_stmt->uint8_val = array_size;
        node_stmt->args.push_back(type_node);
        expect_token(token_t::SEMICOLON);
    }
    else if (peek_token().type == token_t::ASSIGN && is_array) {
        //Array Definition
        expect_token(token_t::ASSIGN);
        node_stmt->type = node_t::ARRAY_DEF;
        node_stmt->str_val = name;
        node_stmt->uint8_val = array_size;
        node_stmt->args.push_back(type_node);
        node* array_node = parse_expr(0);
        if (!node_type_check(array_node, { node_t::ARRAY })) {
            raise_parse_error("rvalue is not an array");
        }   
        node_stmt->args.push_back(array_node);
        expect_token(token_t::SEMICOLON);
    }
    else if (peek_token().type == token_t::SEMICOLON && !is_array) {
        //Variable Declaration
        node_stmt->type = node_t::VARIABLE_DEC;
        node_stmt->str_val = name;
        node_stmt->args.push_back(type_node);
        expect_token(token_t::SEMICOLON);
    }
    else if (peek_token().type == token_t::ASSIGN && !is_array) {
        //Variable Definition
        expect_token(token_t::ASSIGN);
        node_stmt->type = node_t::VARIABLE_DEF;
        node_stmt->str_val = name;
        node_stmt->args.push_back(type_node);
        node_stmt->args.push_back(parse_expr(0));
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
    else {
        raise_parse_error("Invalid declaration or definition");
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
    case token_t::TYPE_UINT8:
    case token_t::TYPE_INT8:   node_stmt = parse_dec_or_def(); break;
     
    case token_t::IF:         node_stmt = parse_if();          break;
    case token_t::WHILE:      node_stmt = parse_while();       break;
    case token_t::FOR:        node_stmt = parse_for();         break;
    case token_t::RETURN:     node_stmt = parse_return();      break;
    case token_t::ASM:        node_stmt = parse_asm();         break;
    case token_t::LEFT_BRACE: node_stmt = parse_block_stmt();  break;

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

struct symbol { int offset = 0; bool is_global = false; };

std::vector<std::unordered_map<std::string, symbol>> st_scopes{ 1 };
std::vector<int> st_marks;
int st_next = 0, st_high = 0;

uint32_t label_index = 0;

void st_begin_function() {
    st_next = st_high = 0;
}

void st_enter() {
    st_scopes.emplace_back(); 
    st_marks.push_back(st_next);
}

void st_exit() { 
    st_scopes.pop_back();
    st_next = st_marks.back(); 
    st_marks.pop_back(); 
}

bool st_declare(const std::string& name) { 
    if (!st_scopes.back().emplace(name, symbol{ st_next, st_scopes.size() == 1 }).second)
        return false;
    st_high = std::max(st_high, ++st_next);
    return true;
}

bool st_declare_array(const std::string& name, int size) {
    if (!st_scopes.back().emplace(name, symbol{ st_next, st_scopes.size() == 1 }).second)
        return false;
    st_next += size;
    st_high = std::max(st_high, st_next);
    return true;
}

bool st_declare_param(const std::string& name, int offset) {
    return st_scopes.back().emplace(name, symbol{ offset, false }).second;
}

const symbol* st_lookup(const std::string& name) {
    for (auto s = st_scopes.rbegin(); s != st_scopes.rend(); ++s)
        if (auto it = s->find(name); it != s->end()) return &it->second;
    return nullptr;
}


bool is_flexible(const node* n) { //can convert to int8
    return n->type == node_t::CONST_UINT8 && n->uint8_val <= 127;
}

node_t binary_type(const node* lhs, const node* rhs) {
    if (lhs->type == node_t::CONST_INT8 && is_flexible(rhs)) return node_t::CONST_INT8;
    if (rhs->type == node_t::CONST_INT8 && is_flexible(lhs)) return node_t::CONST_INT8;
    return (lhs->type == node_t::CONST_UINT8 || rhs->type == node_t::CONST_UINT8) ? node_t::CONST_UINT8 : node_t::CONST_INT8;
}

bool try_const_type_cast(node* node, node_t type) {
    switch (node->type) {
    case node_t::CONST_BOOL: 
    {
        switch (type) {
        case node_t::CONST_BOOL: //BOOL TO BOOL
            return true;
        case node_t::CONST_UINT8: //BOOL TO CHAR
            node->type = node_t::CONST_UINT8;
            node->uint8_val = (uint8_t)(node->bool_val);
            return true;
        case node_t::CONST_INT8: //BOOL TO INT
            node->type = node_t::CONST_INT8;
            node->int8_val = (int8_t)(node->bool_val);
        case node_t::CONST_STRING: //BOOL TO STR
            return false;
        }
    }
    case node_t::CONST_UINT8: 
    {
        switch (type) {
        case node_t::CONST_BOOL: //CHAR TO BOOL
            node->type = node_t::CONST_BOOL;
            node->bool_val = (node->uint8_val != (uint8_t)(0));
            return true;
        case node_t::CONST_UINT8: //CHAR TO CHAR
            return true;
        case node_t::CONST_INT8: //CHAR TO INT
            node->type = node_t::CONST_INT8;
            node->int8_val = (int8_t)(node->uint8_val);
        case node_t::CONST_STRING: //CHAR TO STR
            node->type = node_t::CONST_STRING;
            node->str_val = "" + (node->uint8_val);
            return true;
        }
    }
    case node_t::CONST_INT8: 
    {
        switch (type) {
        case node_t::CONST_BOOL: //INT TO BOOL
            node->type = node_t::CONST_BOOL;
            node->bool_val = (node->int8_val != 0);
            return true;
        case node_t::CONST_UINT8: //INT TO CHAR
            node->type = node_t::CONST_UINT8;
            node->uint8_val = (uint8_t)(node->int8_val);
            return true;
        case node_t::CONST_INT8: //INT TO INT
            return true;
        case node_t::CONST_STRING: //INT TO STR
            return false;
        }
    }
    case node_t::CONST_STRING: 
    {
        switch (type) {
        case node_t::CONST_BOOL: //STRING TO BOOL
            node->type = node_t::CONST_BOOL;
            node->bool_val = (node->str_val != "");
            return true;
        case node_t::CONST_UINT8: //STRING TO CHAR
            node->type = node_t::CONST_UINT8;
            if (node->str_val.empty()) 
                raise_compile_error("Expected non-empty string for type conversion", node->line_number);
            node->uint8_val = node->str_val[0];
            return true;
        case node_t::CONST_INT8: //STRING TO INT
            return false;
        case node_t::CONST_STRING: //STRING TO STRING
            return false;
        }
    }
    }
    return false;
}

void try_fold_to_const(node* n) {
    switch (n->type) {
    case node_t::CONST_BOOL:
    case node_t::CONST_UINT8:
    case node_t::CONST_INT8:
    case node_t::CONST_STRING:
        return;

    case node_t::POS: {
        n = n->args[0];
        if (!node_type_check(n, { node_t::CONST_UINT8, node_t::CONST_INT8 })) break;
        return;
    }
   
    case node_t::NEG: {
        n = n->args[0];
        if (!node_type_check(n, { node_t::CONST_UINT8, node_t::CONST_INT8 })) break;
        try_const_type_cast(n, node_t::CONST_INT8);
        n->int8_val = -n->int8_val;
        return;
    }

    case node_t::PRE_DEC: {
        n = n->args[0];
        if (!node_type_check(n, { node_t::CONST_UINT8, node_t::CONST_INT8 })) break;
        if (n->type == node_t::CONST_UINT8)
            n->uint8_val = --n->uint8_val;
        else if (n->type == node_t::CONST_INT8)
            n->int8_val = --n->int8_val;
        return;
    }

    case node_t::POST_DEC: {
        n = n->args[0];
        if (!node_type_check(n, { node_t::CONST_UINT8, node_t::CONST_INT8 })) break;
        if (n->type == node_t::CONST_UINT8)
            n->uint8_val = n->uint8_val--;
        else if (n->type == node_t::CONST_INT8)
            n->int8_val = n->int8_val--;
        return;
    }

    case node_t::PRE_INC: {
        n = n->args[0];
        if (!node_type_check(n, { node_t::CONST_UINT8, node_t::CONST_INT8 })) break;
        if (n->type == node_t::CONST_UINT8)
            n->uint8_val = ++n->uint8_val;
        else if (n->type == node_t::CONST_INT8)
            n->int8_val = ++n->int8_val;
        return;
    }

    case node_t::POST_INC: {
        n = n->args[0];
        if (!node_type_check(n, { node_t::CONST_UINT8, node_t::CONST_INT8 })) break;
        if (n->type == node_t::CONST_UINT8)
            n->uint8_val = n->uint8_val++;
        else if (n->type == node_t::CONST_INT8)
            n->int8_val = n->int8_val++;
        return;
    }

    case node_t::BIT_AND: {
        node* lhs = n->args[0]; 
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node* rhs = n->args[1];
        try_fold_to_const(rhs);  
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        n->type = node_t::CONST_UINT8;
        n->byte_val = lhs->byte_val & rhs->byte_val;
        n->args.clear();

        return;
    }

    case node_t::BIT_OR: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        n->type = node_t::CONST_UINT8;
        n->byte_val = lhs->byte_val | rhs->byte_val;
        n->args.clear();

        return;
    }

    case node_t::BIT_XOR: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        n->type = node_t::CONST_UINT8;
        n->byte_val = lhs->byte_val ^ rhs->byte_val;
        n->args.clear();

        return;
    }

    case node_t::BIT_NOT: {
        node* rhs = n->args[0];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        n->type = node_t::CONST_UINT8;
        n->byte_val = ~rhs->byte_val;
        n->args.clear();
        return;
    }

    case node_t::LEFT_SHIFT: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        n->type = node_t::CONST_UINT8;
        n->byte_val = lhs->byte_val << rhs->byte_val;
        n->args.clear();
        return;
    }

    case node_t::RIGHT_SHIFT: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;


        return;
    }

    case node_t::LOGICAL_AND: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;
        try_const_type_cast(lhs, node_t::CONST_BOOL);

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;
        try_const_type_cast(rhs, node_t::CONST_BOOL);

        n->type = node_t::CONST_UINT8;
        n->uint8_val = lhs->bool_val && rhs->bool_val;
        n->args.clear();
        return;
    }

    case node_t::LOGICAL_OR: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;
        try_const_type_cast(lhs, node_t::CONST_BOOL);

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;
        try_const_type_cast(rhs, node_t::CONST_BOOL);

        n->type = node_t::CONST_UINT8;
        n->uint8_val = lhs->bool_val | rhs->bool_val;
        n->args.clear();

        return;
    }

    case node_t::LOGICAL_NOT: {
        node* rhs = n->args[0];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;
        try_const_type_cast(rhs, node_t::CONST_BOOL);

        n->type = node_t::CONST_UINT8;
        n->uint8_val = !rhs->bool_val;
        n->args.clear();
        return;
    }

    case node_t::EQU: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8})) break;

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        n->type = node_t::CONST_UINT8;
        n->byte_val = lhs->byte_val == rhs->byte_val;
        n->args.clear();
        return;
    }

    case node_t::NEQ: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        n->type = node_t::CONST_UINT8;
        n->byte_val = lhs->byte_val != rhs->byte_val;
        n->args.clear();
        return;
    }

    case node_t::LEQ: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node_t op = binary_type(lhs, rhs);
        bool res = (op == node_t::CONST_UINT8) ? lhs->uint8_val <= rhs->uint8_val : lhs->int8_val <= rhs->int8_val;

        n->type = node_t::CONST_UINT8;
        n->uint8_val = res ? 1 : 0;
        n->args.clear();

        break;
       
    }

    case node_t::LSS: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node_t op = binary_type(lhs, rhs);
        bool res = (op == node_t::CONST_UINT8) ? lhs->uint8_val < rhs->uint8_val : lhs->int8_val < rhs->int8_val;

        n->type = node_t::CONST_UINT8;
        n->uint8_val = res ? 1 : 0;
        n->args.clear();

        return;
    }

    case node_t::GTR: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node_t op = binary_type(lhs, rhs);
        bool res = (op == node_t::CONST_UINT8) ? lhs->uint8_val > rhs->uint8_val : lhs->int8_val > rhs->int8_val;

        n->type = node_t::CONST_UINT8;
        n->uint8_val = res ? 1 : 0;
        n->args.clear();

        return;
    }

    case node_t::GEQ: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node_t op = binary_type(lhs, rhs);
        bool res = (op == node_t::CONST_UINT8) ? lhs->uint8_val >= rhs->uint8_val : lhs->int8_val >= rhs->int8_val;

        n->type = node_t::CONST_UINT8;
        n->uint8_val = res ? 1 : 0;
        n->args.clear();

        return;
    }

    case node_t::ADD: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        n->type = binary_type(lhs, rhs);;
        if (n->type == node_t::CONST_UINT8)
             n->uint8_val = lhs->uint8_val + rhs->uint8_val;
        else  
            n->int8_val = lhs->int8_val + rhs->int8_val;
        n->args.clear();

        return;
    }

    case node_t::SUB: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;


        return;
    }

    case node_t::MUL: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;


        return;
    }

    case node_t::DIV: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;
        try_const_type_cast(lhs, node_t::CONST_INT8);

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;
        try_const_type_cast(rhs, node_t::CONST_INT8);

        return;
    }

    case node_t::MOD: {
        node* lhs = n->args[0];
        try_fold_to_const(lhs);
        if (!node_type_check(lhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;
        try_const_type_cast(lhs, node_t::CONST_INT8);

        node* rhs = n->args[1];
        try_fold_to_const(rhs);
        if (!node_type_check(rhs, { node_t::CONST_BOOL, node_t::CONST_UINT8, node_t::CONST_INT8 })) break;
        try_const_type_cast(rhs, node_t::CONST_INT8);

        return;
    }

    case node_t::ARRAY: {
        for (uint32_t i = 0; i < n->args.size(); i++) {
            try_fold_to_const(n->args[i]);
        }
        return;
    }
    }

    raise_compile_error("Unable to convert expression to a constant", n->line_number);
}

void asm_write_global_byte(std::stringstream& asm_ss, int addr, uint8_t value) {
    std::string src = "r0";
    if (value != 0) { //Load if non-zero
        asm_ss << std::format("LDI r2 {}\n", value);
        src = "r2";
    }
    if (addr <= 7) {          // offset is int4: -8 to 7
        asm_ss << std::format("STR r0 {} {}\n", src, addr);
    }
    else {
        asm_ss << std::format("LDI ADDR {}\n", addr);
        asm_ss << std::format("STR ADDR {}\n", src);
    }
}


void asm_store_global(std::stringstream& asm_ss, node* g) {
    if (g->type == node_t::VARIABLE_DEC || g->type == node_t::VARIABLE_DEF) {
        int addr = st_next;
        if (addr + 1 > 240)
            raise_compile_error("Bad size or out of data memory", g->line_number);
        asm_ss << std::format("// global {} at address {}\n", g->str_val, addr);
        
        if (g->type == node_t::VARIABLE_DEC) {
            asm_write_global_byte(asm_ss, addr, 0);
        }
        else {
            try_fold_to_const(g->args[1]);
            asm_write_global_byte(asm_ss, addr, g->args[1]->byte_val);
        }

        if (!st_declare(g->str_val)) {
            raise_compile_error("Redeclared variable", g->line_number);
        }
    }
    else if (g->type == node_t::ARRAY_DEC || g->type == node_t::ARRAY_DEF) {
        uint8_t array_size = g->uint8_val;
        int addr = st_next;
        if (addr + array_size > 240)
            raise_compile_error("Bad size or out of data memory", g->line_number);
       
        asm_ss << std::format("// global {} at address {}\n", g->str_val, addr);

        if (g->type == node_t::ARRAY_DEF && g->args[1]->args.size() > array_size) {
            raise_compile_error("Too many initializers", g->line_number);
        }

        for (int i = 0; i < array_size; i++) {
            if ( g->type == node_t::ARRAY_DEF && i < g->args[1]->args.size()) {//write const
                try_fold_to_const(g->args[1]->args[i]);
                asm_write_global_byte(asm_ss, addr + i, g->args[1]->args[i]->byte_val);
            }
            else {//write 0
                asm_write_global_byte(asm_ss, addr + i, 0);
            }
        }

        if (!st_declare_array(g->str_val, array_size)) {
            raise_compile_error("Redeclared array", g->line_number);
        }
        
    }
    else {
        raise_compile_error("Invalid global declaration or definition", g->line_number);
    }
}

enum class access_t : uint8_t {LOAD, STORE,};

void asm_expr(std::stringstream& asm_ss, const node* expr);

void asm_stmt(std::stringstream& asm_ss, const node* stmt);

void asm_access(std::stringstream& asm_ss, access_t access_type, const std::string& reg, const symbol& sym) {
    std::string base = sym.is_global ? "r0" : "BP"; //Globals start from 0 and Locals start from BP
    int low = sym.is_global ? 0 : -8;               //No lower offset for Globals but Locals can offset down by 8

    if (sym.offset >= low && sym.offset <= 7) {     //LOD or STR relative to base by offset
        switch (access_type) {
        case access_t::LOAD:
            asm_ss << std::format("LOD {} {} {}\n", base, reg, sym.offset); // reg <- Mem[base  + sym.offset]
            return;
        case access_t::STORE:
            asm_ss << std::format("STR {} {} {}\n", base, reg, sym.offset); // Mem[base + sym.offset] <- reg
            return;
        }   
    }

    if (sym.is_global)
        asm_ss << std::format("LDI ADDR {}\n", sym.offset);
    else {
        asm_ss << "MOV BP ADDR\n";
        asm_ss << std::format("ADI ADDR {}\n", sym.offset);
    }
        
    switch (access_type) {
    case access_t::LOAD:
        asm_ss << std::format("LOD ADDR {}\n", reg);
        return;
    case access_t::STORE:
        asm_ss << std::format("STR ADDR {}\n", reg);
        return;
    }
}

void asm_expr(std::stringstream& asm_ss, const node* expr) {
    
}

void asm_call(std::stringstream& asm_ss, const node* func_call) {
    std::string func_name = func_call->str_val;

    asm_ss << "//Save caller's BP\n";
    asm_ss << "STR SP BP\n";
    asm_ss << "ADI SP 1\n";

    for (const node* arg : func_call->args) {
        asm_expr(asm_ss, arg);   //Evaluate arg and put result in r1
        asm_ss << "STR SP r1\n"; //Save arg to stack
        asm_ss << "ADI SP 1\n";  //Increment stack
    }

    asm_ss << std::format("CAL .{}\n", func_name); //call
    asm_ss << "MOV BP SP\n"; // SP = callee's BP
    asm_ss << std::format("ADI SP -{}\n", func_call->args.size() + 1);
    asm_ss << "LOD SP BP\n"; // restore caller's BP
    asm_ss << "RET\n";
}

void asm_branch_if_false(std::stringstream& asm_ss, const node* condiion, const std::string target_label) {
    asm_expr(asm_ss, condiion); //Evaluate expression and save result in r1
    asm_ss << "CMP r1 r0\n";
    asm_ss << std::format("BRH eq {}",target_label);
}

void asm_stmt(std::stringstream& asm_ss, const node* stmt) {
    switch (stmt->type) {
    case node_t::STMT_BLOCK: {
        st_enter();
        for (node* stmt : stmt->args)
            asm_stmt(asm_ss, stmt);
        st_exit();
        break;
    }

    case node_t::IF: {
        node* condition = stmt->args[0];
        node* stmt_if_true = stmt->args[1];
        std::string end_label = std::format(".if_end_{}\n", label_index++);
        asm_branch_if_false(asm_ss, condition, end_label); //Jump to end if false
        asm_stmt(asm_ss, stmt_if_true);                    //Continue if true
        asm_ss << end_label;
        break;
    }

    case node_t::IF_ELSE: {
        node* condition = stmt->args[0];
        node* stmt_if_true = stmt->args[1];
        node* stmt_if_false = stmt->args[2];
        uint32_t l = label_index++;
        std::string else_label = std::format(".if_else_{}\n", l);
        std::string end_label = std::format(".if_end_{}\n", l);

        asm_branch_if_false(asm_ss, condition, else_label); //Jump to end if false
        asm_stmt(asm_ss, stmt_if_true);                    //Continue if true
        asm_ss << std::format("JMP {}\n", end_label);      //Jump to end
        asm_ss << else_label;
        asm_stmt(asm_ss, stmt_if_false);
        asm_ss << end_label;
        break;
    }

    case node_t::FOR: {
        node* init = stmt->args[0];
        node* condition = stmt->args[1];
        node* increment = stmt->args[2];
        node* body = stmt->args[3];
        uint32_t l = label_index++;

        std::string start_label = std::format(".for_start_{}\n",l);
        std::string end_label = std::format(".for_end_{}\n", l);

        st_enter(); //begin for scope
        if(init->type != node_t::EMPTY_STMT)
            asm_stmt(asm_ss, init);
        asm_ss << start_label;
        if (condition->type != node_t::EMPTY_STMT)
            asm_branch_if_false(asm_ss, condition, end_label);
        asm_stmt(asm_ss,body);
        if (increment->type != node_t::EMPTY_STMT)
            asm_stmt(asm_ss, increment);
        asm_ss << std::format("JMP {}\n", start_label);
        asm_ss << end_label;
        st_exit();

        break;
    }

    case node_t::WHILE: {
        node* condition = stmt->args[0];
        node* stmt_while_true = stmt->args[1];
        uint32_t l = label_index++;

        std::string start_label = std::format(".while_start_{}\n", l);
        std::string end_label = std::format(".while_end_{}\n", l);

        asm_ss << start_label;
        asm_branch_if_false(asm_ss, condition, end_label);
        asm_stmt(asm_ss, stmt_while_true);
        asm_ss << std::format("JMP {}\n", start_label);
        asm_ss << end_label;
        break;
    }

    case node_t::RETURN: {
        if (!stmt->args.empty())
            asm_expr(asm_ss, stmt->args[0]);
        asm_ss << "RET\n";
        break;
    }

    case node_t::ASM:

    case node_t::VARIABLE_DEC:
    case node_t::VARIABLE_DEF: {
        std::string name = stmt->str_val;
        if (!st_declare(name))
            raise_compile_error("Redeclared variable", stmt->line_number);

        if (stmt->type == node_t::VARIABLE_DEF) {//Initialized
            asm_expr(asm_ss, stmt->args[1]);
            asm_access(asm_ss, access_t::STORE, "r1", *st_lookup(name));
        }
        break;
    }

    case node_t::ARRAY_DEC:
    case node_t::ARRAY_DEF: {    
        int8_t size = stmt->int8_val;
        if (!st_declare_array(stmt->str_val, size))
            raise_compile_error("Redeclared variable", stmt->line_number);

        int base = st_next;
        if (stmt->type == node_t::ARRAY_DEF) {
            const auto& array_elements = stmt->args[1]->args;

            if ((int)array_elements.size() > size)
                raise_compile_error("Too many initializers", stmt->line_number);

            for (int i = 0; i < size; i++) {
                std::string src = "r0";      //zero-fills missing elements
                if (i < (int)array_elements.size()) {
                    asm_expr(asm_ss, array_elements[i]);
                    src = "r1";
                }
                asm_access(asm_ss, access_t::STORE, src, symbol{ base + i, false });
            }
        }

        if (!st_declare_array(stmt->str_val, size))
            raise_compile_error("Redeclared variable", stmt->line_number);
         
        break;
    }

    default: {
        asm_expr(asm_ss, stmt);
    }
    }
}

void asm_function_def(std::stringstream& asm_ss, const node* func_def) {
    st_begin_function();
    st_enter();
    int count = (int)(func_def->args.size() - 1);
    for (int i = 0; i < count; i++) {
        if (!st_declare_param(func_def->args[i]->str_val, i - count)) {
            raise_compile_error("Duplicate parameter", func_def->line_number);
        }        
    }
    asm_ss << std::format(".{}\n", func_def->str_val);
    asm_ss << "MOV SP BP\n";
    asm_ss << std::format("ADI SP {}_frame_size\n", func_def->str_val);
    const auto& body = func_def->args.back()->args;
    for (const node* body_stmt : body) asm_stmt(asm_ss, body_stmt); 
    st_exit();
    if (body.empty() || body.back()->type != node_t::RETURN)
        asm_ss << "RET\n";
    asm_ss << std::format("define {}_frame_size {}\n", func_def->str_val, st_high);
}

std::string assemble(const node* ast) {
    if (ast->type != node_t::PROGRAM) raise_compile_error("Not the start of a program AST");

    std::stringstream asm_ss;
    asm_ss << "//Definitions\n";
    asm_ss << "define ADDR 13\n";
    asm_ss << "define SP 14\n";
    asm_ss << "define BP 15\n\n";

    std::vector<node*> global_variables;
    std::vector<node*> functions;

    for (node* n : ast->args) {
        switch (n->type) {
        case node_t::VARIABLE_DEC: case node_t::VARIABLE_DEF:
            global_variables.push_back(n);
            break;
        case node_t::FUNC_DEC: case node_t::FUNC_DEF:
            functions.push_back(n);
            break;
        default:
            raise_compile_error("Unexpected statement", n->line_number);
        }
    }

    //Go through globals, add to symbol table, push STR instructions to asm_ss
    asm_ss << "//Store Global Variables\n";
    for (node* g : global_variables) {
        asm_store_global(asm_ss, g);
    }
    asm_ss << "\n\n";

    //Get function names
    std::unordered_set<std::string> declared_functions, defined_functions;
    for (const node* f : functions) {
        std::string f_name = f->str_val;
        declared_functions.insert(f_name);
        if (f->type == node_t::FUNC_DEF && !defined_functions.insert(f_name).second)
            raise_compile_error("Function defined twice", f->line_number);
    }
    if (!defined_functions.count("main")) raise_compile_error("No main function");

    // add call to main
    asm_ss << "//Set up stack and call main\n";
    asm_ss << std::format("LDI SP {}\n", st_next);
    asm_ss << "LDI BP 0\n";
    asm_ss << "CAL .main\n";
    asm_ss << "HLT\n\n";

    
    //Go through functions, add to symbol table, push instructions to asm_ss
    for (const node* f : functions) {
        if (f->type == node_t::FUNC_DEF) {//Add the instructions for a defined function

        }
    }
        
    return asm_ss.str();
}


void compile(const std::string& filename) {
    std::ifstream source_file(filename);

    if (!source_file.is_open()) {
        std::cerr << "Failed to open file.\n";
        exit(-1);
    }

    std::stringstream buffer;
    buffer << source_file.rdbuf();
    std::string source_code = buffer.str();

    tokenize(source_code);
    node* ast = parse_program();
    print_ast(ast);
    std::string asm_code = assemble(ast);

    std::cout << asm_code << "\n";
}

int main()
{
    compile("test.c");
}