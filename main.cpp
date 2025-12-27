#include <iostream>
#include "Control.h"


void read_file(Control& c, const char* file_name){
    try {c << file_name;} //will throw if cant open or something wrong
    catch (logic_error& e) {
        cerr << e.what()<< "\n"; //print the relevant message
        exit(-1);
    }
}

int main(int argc,const char* argv[]) {
    Control c;
    //read the files without the output (if exists)
    for (int i = 1; i < argc-1; ++i) {read_file(c, argv[i]);}

    string last_file = argv[argc-1], output = "output.dat";
    // checks if the user entered an output file
    if(last_file.substr(0, 4) != "[-o]") {read_file(c, argv[argc-1]);}
    else{ output = last_file.substr(4);}

    //output file
    ofstream out(output);
    out << c;

    c.find_route(); //interaction with user
    return 0;
}

