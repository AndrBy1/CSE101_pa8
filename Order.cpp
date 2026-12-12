/***
* Andrew Byi
* abyi 
* 2024 Winter CSE101 PA8
* Order.cpp
* Takes in input from text files and put them into Binary Search Trees using Dictionary.h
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
    valType i = 1;
    while(getline(in, k))
    {
        D.setValue(k, i);
        i++;
    }
    out << D << endl << D.pre_string() << endl;
    in.close();
    out.close();
    return( EXIT_SUCCESS );
}