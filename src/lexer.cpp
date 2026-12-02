#include <iostream>
#include <vector>
#include <string_view>
using namespace std;

enum class TokenType{
  
      WORD,
      REDIRECT_IN,
      REDIRECT_OUT,
      PIPE,
      OR,
      AND,
     APPEND_REDIRECT
};


class Token{
   TokenType type;
   string value;

public:
   Token(TokenType type , string value){
     this->type = type;
      this->value = value;
   }

   TokenType getType(){
      return this->type;
   }

   string getValue(){
      return value;
   }
};


class TokenReader{
     string_view input;
     string_view delimiters;
     unsigned int pos  = 0;

public:
   TokenReader(string_view input , string_view delimiters){
      this->input =  input;
      this->delimiters = delimiters;
   }

  string_view next(){
      
      if(pos >= input.size()){
         return "";
      }
      
       while(pos < input.size() && delimiters.find(input[pos]) !=string::npos){


            if(input[pos] == '&' && input[pos+1] == '&'){
                unsigned int past = pos;
                pos += 2;
                return input.substr(past , 2);
            }

            if(input[pos] == '|' && input[pos +1] == '|'){
               unsigned int past = pos;
                pos += 2;
                return input.substr(past , 2);
            }
            
            if(input[pos] == '>' && input[pos +1] == '>'){
                unsigned int past = pos;
                pos += 2;
                return input.substr(past , 2);
            }
         

            if(input[pos] != ' '){
              unsigned int past = pos;
              ++pos;
              return input.substr(past , 1);
             }
            else{
               ++pos;
            }
         }
      
      unsigned int start = pos;

      while(pos < input.size() && !(delimiters.find(input[pos]) != string::npos)){
         ++pos;
      }

      return  input.substr(start , pos-start);
   }

};

vector<Token> getCommand(){

   string line;
   getline(cin , line);
   vector<Token> tokens;
   string token; 
   TokenReader rd(line ," |;<>");
   

   while((token =  rd.next()) != ""){
   
      if(token == "|"){
         tokens.emplace_back(TokenType::PIPE , token);
      }

      else if(token == ">"){
         tokens.emplace_back(TokenType::REDIRECT_OUT , token);
      }

      else if(token == "<"){
         tokens.emplace_back(TokenType::REDIRECT_IN , token);
      }

      else if(token == "&&"){
         tokens.emplace_back(TokenType::AND , token);
      }

      else if(token == "||"){
         tokens.emplace_back(TokenType::OR , token);
      }
      else if(token == ">>"){
         tokens.emplace_back(TokenType::APPEND_REDIRECT,token);
      }

      else{
          tokens.emplace_back(TokenType::WORD , token);
      }
   }

   return tokens;
}

int main(){

   vector<Token> v;

   v =  getCommand();
   for(Token x:v){
    
      cout<<x.getValue()<<" " << static_cast<int>(x.getType()) <<"\n";
         
   }

  return 0;
}
