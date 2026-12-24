#pragma once
#include <string>
#include <unordered_map>

#include "numeric_parsing.h"

enum class token_type {
    UNDEF,

    //Types
    VOID,
    CHAR,
    DOUBLE,
    FLOAT,
    INT,
    LONG,
    SHORT,
    BOOL,
    ENUM,
    STRUCT,
    UNION,

    //Type modifiers
    SIGNED,
    UNSIGNED,

    //Const qualifier
    CONST,

    //Statements
    IF,
    ELSE,
    BREAK,
    CONTINUE,
    DO,
    WHILE,
    FOR,
    GOTO,
    RETURN,
    SWITCH,
    CASE,

    SIZEOF,
    TYPEDEF,

    //Operators
    ASSIGN,         //  =
    PLUS_ASSIGN,    // +=
    MINUS_ASSIGN,   // -=
    MUL_ASSIGN,   // *=
    DIVIDE_ASSIGN,  // /=
    MOD_ASSIGN,     // %=
    PLUS,           //  +
    PLUS_PLUS,      // ++
    MINUS,          //  -
    MINUS_MINUS,    // --
    STAR,           //  *
    DIVIDE,         //  /
    MOD,            //  %
    PERIOD,         //  .
    ARROW,          // ->
    LSS,            //  <
    GTR,            //  >
    EQU,            // ==
    NEQ,            // !=
    LEQ,            // <=
    GEQ,            // >=
    AND,            // &&
    OR,             // ||
    XOR,            //  ^
    NOT,            //  !
    BIT_AND,        //  &
    BIT_OR,         //  |
    BIT_NOT,        //  ~
    BIT_LSH,        // <<
    BIT_RSH,        // >>
    UNARY_PLUS,
    UNARY_MINUS,
    DEREF,
    ADDR_OF,

    //Literals
    LITERAL_STR,
    LITERAL_DBL,
    LITERAL_FLT,
    LITERAL_INT,
    LITERAL_BOOL,

    //Other
    IDENTIFIER,
    LABEL,
    OPEN_PAREN,
    CLOSE_PAREN,
    OPEN_BRACE,
    CLOSE_BRACE,
    OPEN_SQR_BRACKET,
    CLOSE_SQR_BRACKET,
    COMMA,
    SEMICOLON,
    COLON,
    END_OF_FILE
};

std::unordered_map<std::string, token_type> tokens_map = {
    {"void",token_type::VOID},
    {"bool",token_type::BOOL},
    {"char",token_type::CHAR},
    {"double",token_type::DOUBLE},
    {"float",token_type::FLOAT},
    {"int",token_type::INT},
    {"long",token_type::LONG},
    {"short",token_type::SHORT},

    {"enum",token_type::ENUM},
    {"struct",token_type::STRUCT},
    {"union",token_type::UNION},

    {"signed",token_type::SIGNED},
    {"unsigned",token_type::UNSIGNED},
    
    {"const",token_type::CONST},

    {"if",token_type::IF},
    {"else",token_type::ELSE},
    {"break",token_type::BREAK},
    {"continue",token_type::CONTINUE},
    {"do",token_type::DO},
    {"while",token_type::WHILE},
    {"for",token_type::FOR},
    {"goto",token_type::GOTO},
    {"return",token_type::RETURN},
    {"switch",token_type::SWITCH},
    {"case",token_type::CASE},

    {"sizeof",token_type::SIZEOF},
    {"typedef",token_type::TYPEDEF},

    {"=",token_type::ASSIGN},
    {"+=",token_type::PLUS_ASSIGN},
    {"-=",token_type::MINUS_ASSIGN},
    {"*=",token_type::MUL_ASSIGN},
    {"/=",token_type::DIVIDE_ASSIGN},
    {"%=",token_type::MOD_ASSIGN},
    {"+",token_type::UNDEF},
    {"++",token_type::PLUS_PLUS},
    {"-",token_type::MINUS},
    {"--",token_type::MINUS_MINUS},
    {"*",token_type::UNDEF},
    {"%",token_type::MOD},
    {".",token_type::PERIOD},
    {"->",token_type::ARROW},
    {"<",token_type::LSS},
    {">",token_type::GTR},
    {"<=",token_type::LEQ},
    {">=",token_type::GEQ},
    {"&&",token_type::AND},
    {"||",token_type::OR},
    {"^",token_type::XOR},
    {"!",token_type::NOT},
    {"&",token_type::UNDEF},
    {"|",token_type::BIT_OR},
    {"~",token_type::BIT_NOT},
    {"<<",token_type::BIT_LSH},
    {">>",token_type::BIT_RSH},

    {"{",token_type::OPEN_BRACE},
    {"}",token_type::CLOSE_BRACE},
    {"(",token_type::OPEN_PAREN},
    {")",token_type::CLOSE_PAREN},
    {"[",token_type::OPEN_SQR_BRACKET},
    {"]",token_type::CLOSE_SQR_BRACKET},

    {",",token_type::COMMA },
    {";", token_type::SEMICOLON },
    {":",token_type::COLON},
};

struct token_info {
    std::string line;
    uint32_t line_number = 0;
};

struct token {
    std::string value;
    token_type type = token_type::UNDEF;
    token_info info;

    token(std::string value, token_type type) :
        value(value), type(type)
    {
    }
};


bool is_valid_identifier(const std::string& str) {
    //              A               Z                  a               z                 _
    if ( !( (str[0] >= 65 && str[0] <= 90) || (str[0] >= 97 && str[0] <= 122) || str[0] == 95 ) )
        return false;
    for (size_t i = 1; i < str.length(); i++) {
        //              A               Z                  a               z                   0             9                _
        if (!( (str[i] >= 65 && str[i] <= 90) || (str[i] >= 97 && str[i] <= 122) || (str[i] >= 48 && str[i]<=57) || str[i] == 95) )
            return false;
    }
    return true;
}

void raise_token_error(const std::string& err) {
    std::cout << "TOKEN ERROR : " << err << '\n';
    exit(-1);
}

void save_token(std::string& token_value, std::vector<token>& tokens) {
    if (token_value != "") {
        if (tokens_map.contains(token_value)) {
            tokens.emplace_back(token_value, tokens_map[token_value]);
        }
        else if (try_parse_int(token_value) || try_parse_hex(token_value) || try_parse_bin(token_value)) {
            tokens.emplace_back(token_value, token_type::LITERAL_INT);
        }
        else if (try_parse_dbl(token_value)) {
            tokens.emplace_back(token_value, token_type::LITERAL_DBL);
        }
        else if (try_parse_flt(token_value)) {
            tokens.emplace_back(token_value, token_type::LITERAL_FLT);
        }
        else if (try_parse_bool(token_value)) {
            tokens.emplace_back(token_value, token_type::LITERAL_BOOL);
        }
        else if (is_valid_identifier(token_value)) {
            tokens.emplace_back(token_value, token_type::IDENTIFIER);
        }
        else {
            raise_token_error("Invalid identifier token -> " + token_value);
        }
        token_value = "";
    }
}

std::vector<token> tokenize(const std::string& filename) {
    //removal of comments
    //expansion of macros
    //expansion of included files

    std::ifstream source_file(filename);
    std::string source_code;
    char c;
    while (source_file.get(c)) source_code += c;

    std::unordered_map<std::string, std::string> preprocessor_defines;

    //Evaluate all #includes and save all #defines
    for (size_t index = 0; index < source_code.length(); index++) {
        if (source_code[index] == '#') {
            //preprocessor macros
            std::string macro_type;
            while (source_code[index] != ' ') {
                macro_type += source_code[index];
                index++;
            }
            if (macro_type == "#include") {
                size_t start_index = index - macro_type.length();
                std::string include_filename;
                index++;
                while (source_code[index] != '\n' && index < source_code.length()) {
                    include_filename += source_code[index];
                    index++;
                }
                std::string include_source_code;
                std::ifstream include_file(include_filename.substr(1, include_filename.length() - 2));
                char c;
                while (include_file.get(c)) {
                    include_source_code += c;
                }
                source_code = source_code.erase(start_index, index - start_index);
                source_code.insert(start_index, include_source_code);
                index = start_index - 1;
            }
            else if (macro_type == "#define") {
                size_t start_index = index - macro_type.length();
                std::string define_name;
                index++;
                while (source_code[index] != ' ') {
                    define_name += source_code[index];
                    index++;
                }
                index++;
                std::string define_value;
                while (source_code[index] != '\n' && index < source_code.length()) {
                    define_value += source_code[index];
                    index++;
                }
                index++;
                preprocessor_defines[define_name] = define_value;
                source_code = source_code.erase(start_index, index - start_index);
                index = start_index - 1;
            }
            else if (macro_type == "#undef") {
                std::string define_name;
                index++;
                while (source_code[index] != ' ') {
                    define_name += source_code[index];
                    index++;
                }
                index++;
                preprocessor_defines[define_name] = "";
            }
        }
    }

    //Remove all comments and extra spacing
    std::string source_code_no_comments;
    for (size_t index = 0; index < source_code.length(); index++) {
        if (source_code[index] == '/' && source_code[index + 1] == '/') {
            //comment, skip to newline char
            while (source_code[index] != '\n' && index < source_code.length()) index++;
            index--;
        }
        else if (source_code[index] == '"') {
            //string, skip to end of string
            source_code_no_comments += source_code[index];
            index++;
            while (true) {
                if (source_code[index] == '"' && source_code[index - 1] != '\\') {
                    break;
                }
                source_code_no_comments += source_code[index];
                index++;
            }
            source_code_no_comments += source_code[index];
        }
        else if (source_code[index] == ' ' || source_code[index] == '\t') {
            //extra spaces or tabs
            source_code_no_comments += ' ';
            while (source_code[index] == ' ' || source_code[index] == '\t') index++;
            index--;
        }
        else {
            source_code_no_comments += source_code[index];
        }
    }
    source_code = source_code_no_comments;

    //Remove all blank lines, leading space and trailing space
    std::string source_code_no_space;
    for (size_t index = 0; index < source_code.length(); index++) {
        //get line
        std::string line;
        while (source_code[index] != '\n' && index < source_code.length()) {
            line += source_code[index];
            index++;
        }
        line += '\n';

        if (line != "") {
            //remove all leading and trailing space
            size_t start_index = 0;
            size_t end_index = line.length() - 1;
            while (line[start_index] == ' ' || line[start_index] == '\t') start_index++;
            while (end_index > 0 && (line[end_index] == ' ' || line[end_index] == '\t')) end_index--;
            source_code_no_space += line.substr(start_index, end_index - start_index + 1);
        }
    }
    source_code = source_code_no_space;

    //Tokenize
    std::string token_value;
    std::vector<token> tokens;

    for (size_t index = 0; index < source_code.length(); index++) {
        if (source_code[index] == ' ' || source_code[index] == '\n') {
            //save current token
            save_token(token_value, tokens);
        }
        else if (tokens_map.contains(std::string(1, source_code[index]))) {
            if (tokens_map.contains(source_code.substr(index, 2))) {
                //double char operator
                save_token(token_value, tokens);
                std::string op = source_code.substr(index, 2);
                tokens.emplace_back(op,tokens_map[op]);
                index++;
            }
            else {
                //single char operator
                save_token(token_value, tokens);
                std::string op = std::string(1, source_code[index]);
                tokens.emplace_back(op,tokens_map[op]);
            }
        }
        else if (source_code[index] == '"') {
            //get full string
            token_value += source_code[index];
            index++;
            while (true) {
                if (source_code[index] == '"' && source_code[index - 1] != '\\')
                    break;
                token_value += source_code[index];
                index++;
            }
            token_value += source_code[index];
            if (token_value != "") {
                tokens.emplace_back(token_value.substr(1,token_value.size()-2), token_type::LITERAL_STR);
                token_value = "";
            }
        }
        else {
            //just add char to current token
            token_value += source_code[index];
        }
    }

    tokens.push_back(token("", token_type::END_OF_FILE));


    //check for unary or binary operators
    for (size_t i = 0; i < tokens.size(); i++) {
        token token = tokens[i];

        if (token.type == token_type::UNDEF) {
            //go through possibilities and figure out if it is unary or binary

        }
    }
    return tokens;
}
