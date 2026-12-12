/***
* Andrew Byi
* abyi 
* 2024 Winter CSE101 PA8
* WordFrequency.cpp
* Takes in input from text and puts them into RB tree alphabetically then outputs the amount of each words using Dictionary.h

***/ 

#include <fstream>
#include "Dictionary.h"

using namespace std;

int main(int argc, char * argv[])
{
    ifstream in;
    ofstream out;
    // check command line for correct number of arguments
    if( argc != 3 ){
        cerr << "Usage: " << argv[0] << " <input file> <output file>" << endl;
        return(EXIT_FAILURE);
    }
    // open files for reading and writing 
    in.open(argv[1]);
    if( !in.is_open() ){
        cerr << "Unable to open file " << argv[1] << " for reading" << endl;
        return(EXIT_FAILURE);
    }
    out.open(argv[2]);
    if( !out.is_open() ){
        cerr << "Unable to open file " << argv[2] << " for writing" << endl;
        return(EXIT_FAILURE);
    }
    Dictionary D = Dictionary();
    keyType k;
    size_t begin, end, len;
    keyType line;
    string delim = " \t\\\"\',<.>/?;:[{]}|`~!@#$%^&*()-_=+0123456789";
    
    //valType* c;
    while(getline(in, line))
    {
        len = line.length();
        for(size_t i = 0; i < len; i++)
        {
            line[i] = tolower(line[i]);
        }
        // get tokens in this line

        // get first token
        begin = min(line.find_first_not_of(delim, 0), len);
        end   = min(line.find_first_of(delim, begin), len);
        k = line.substr(begin, end-begin);

        while( k!="" )
        {// we have a token
            // update token buffer
            
            if(D.contains(k))
            {
                D.getValue(k)++;
            }
            else
            {
                D.setValue(k, 1);
            }
            // get next token
            begin = min(line.find_first_not_of(delim, end+1), len);
            end   = min(line.find_first_of(delim, begin), len);
            k = line.substr(begin, end-begin);
            
        }
    }
    out << D << endl;
    in.close();
    out.close();
    return( EXIT_SUCCESS );
}