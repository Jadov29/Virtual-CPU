#pragma once

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cctype>
#include <unordered_map>
#include "Opcode.h"

class Assembler{
    public:
        vector<string> tokenize (const string& instruction){
            vector<string> tokens;
            string temp_word = "";
            for(size_t i = 0; i < instruction.size(); i++){
                if (isspace(static_cast<unsigned char>(instruction[i]))){
                    if(!temp_word.empty()){
                    tokens.push_back(temp_word);
                    temp_word = "";
                    }
                }else if(instruction[i] == ',' || instruction[i] == ':' ){
                    if(!temp_word.empty()){
                        tokens.push_back(temp_word);
                        temp_word = "";
                    }
                    tokens.push_back(string(1, instruction[i]));
                }else if(instruction[i] ==  ';'){
                    break;
                }else{
                    temp_word += instruction[i];
                }
            }
            if(!temp_word.empty()){
                tokens.push_back(temp_word);
            }
            return tokens;
        }

        vector<vector<string>> tokenize_program(string& instruction_program){
           
            vector<vector<string>> program = {};
            istringstream stream(instruction_program);
            string line;

            while(getline(stream, line)){
                vector<string> token = tokenize(line);

                if(!token.empty()){
                    program.push_back(token);
                }
            }
            return program;
        }

};