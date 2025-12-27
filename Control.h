
#ifndef EX5_CONTROL_H
#define EX5_CONTROL_H
#include "Graph.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;


class Control {
    //this class will take care to the interaction with user and building the graph from
public:
    //c'tor, will initilize empty Graph
    Control():g(){}

    //this operator take string (filename) and try to open the file and to take the info from the file (vertexes and weight of edge)
    Control& operator<<(const string&);

    //will print the Graph to the given ostrem
    friend ostream& operator<<(ostream& out,Control& c){
        out<<c.g;
        return out;
    }

    // this function will handle the interaction with the user
    void find_route();
private:
    //function to help with operator << of the file
    bool check_string(const string& line);
    //fields, Graph
    Graph g;

};


#endif //EX5_CONTROL_H
