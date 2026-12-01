#include "TextBuffer.hpp"
#include <cassert>
#include <iostream>

TextBuffer::TextBuffer(): cursor(data.end()), row(1), column(0), index(0){}

bool TextBuffer::forward() {
  if (cursor == data.end()) {
    return false;
  }
  if (*cursor == '\n') {
    row++;
    column = 0;
  } 
  else {
    column++;
  }
  ++cursor;
  index++;
  return true;
}


bool TextBuffer::backward(){
    if(cursor == data.begin()){
        return false;
    }
    --cursor;
    index--;
    if(*cursor == '\n'){
        row--;
        column = compute_column();
    }
    else{
        column--;
    }
    return true;
}

void TextBuffer::insert(char c){
    data.insert(cursor, c);
    index++;
    if(c == '\n'){
        row++;
        column = 0;
    }
    else{
        column++;
    }
}

bool TextBuffer::remove(){
    if(cursor == data.end()){
        return false;
    }
    else{
        cursor = data.erase(cursor);
        return true;
    }
    
}

void TextBuffer::move_to_row_start(){
    while(column > 0){
        backward();
    }
}

void TextBuffer::move_to_row_end(){
    while(!is_at_end() && *cursor != '\n'){
        forward();
    }
}

void TextBuffer::move_to_column(int new_column){
    move_to_row_start();
    while (column < new_column && !is_at_end() && *cursor != '\n'){
        forward();
    }
}

bool TextBuffer::up(){
    if(row == 1){
        return false;
    }
    int saved = column;
    move_to_row_start();
    backward();
    move_to_column(saved);
    return true;
}

bool TextBuffer::down(){
    int saved = column;
    move_to_row_end();
    if(is_at_end()){
        move_to_column(saved);
        return false;
    }
    forward();
    move_to_column(saved);
    return true;
}

bool TextBuffer::is_at_end() const{
    return cursor == data.end();
}

char TextBuffer::data_at_cursor() const{
    return *cursor;
}

int TextBuffer::get_row() const{
    return row;
}

int TextBuffer::get_column() const{
    return column;
}

int TextBuffer::get_index() const{
    return index;
}

int TextBuffer::size() const{
    return static_cast<int>(data.size());
}

std::string TextBuffer::stringify() const{
    return std::string(data.begin(), data.end());
}

int TextBuffer:: compute_column() const{
    Iterator it = cursor;
    int col = 0;
    while (it != data.begin()){
        Iterator before = it;
        --before;
        if(*before != '\n'){
            --it;
            col++;
        }
        else{
            break;
        }
    }
    return col;
}
