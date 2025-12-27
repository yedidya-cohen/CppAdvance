#include "Control.h"


//
Control &Control::operator<<(const string& str) {
    // checking if we can open the input file
    fstream file(str);
    if (!file.is_open()) {
        throw logic_error("ERROR: <" + str + "> does not exist or cannot be opened\n");
    }
    string line;
    // reading lines in the file
    while (getline(file, line)){
        // if the string is invalid (not by format) throw error
        if(!check_string(line)){
            throw logic_error("ERROR: node definition in <input> is invalid\n");
        }
    }
    return *this;
}

bool Control::check_string(const string & line) {
    // return false if the string is invalid otherwise return true
    stringstream ss(line);
    vector<string> check_input;
    string temp;
    int time;
    // reads the whole line, spacing by \t
    while (getline(ss, temp, '\t')){
        check_input.push_back(temp);
    }
    // [0] = source, [1] = destination, [2] = time
    // checks if the input is valid
    if (check_input.size() != 3) {return false;}
    if (check_input[0].size()>16 || check_input[1].size()>16) {return false;}
    // checks if the time is int and valid
    try{
        time = stoi(check_input[2]);
        if (time<0)
            throw time;
    }catch (...){
        return false;
    }
    //insert edge and vertex
    g.add_vertex(check_input[0]);
    g.add_vertex(check_input[1]);
    // saves last weight
    int weight = g.get_weight(check_input[0], check_input[1]);
    // checks if already exists or if the new weight is smaller, update
    if ( weight == -1)
    {
        g.add_edge(check_input[0],check_input[1],time);
    } else if(time<weight){
        g.update_edge(check_input[0],check_input[1],time);
    }
    return true;
}
//interaction with user
void Control::find_route() {
    string source_loc;
    //as long its not exit
    while (true){
        cin>>source_loc;
        //check if the input is: "exit"
        if(source_loc == "exit") break;
        //check to see if the location that the user enter is exsist in graph, if no: print message and wait for next
        if(!g.is_exist(source_loc)){
            cout<< source_loc <<" does not exist in the current network\n";
            continue;
        }
        //get the connected vertexes from the Graph
        vector<string> connected =  g.get_connected(source_loc);
        //if there is no neighbors, print message and continue
        if(connected.size() == 1){
            cout<<source_loc<<" : no outbound travel\n";
            continue;
        }
        //go threw all the testing, now printing the connected vertexes
        for (size_t i = 0; i < connected.size() - 1; ++i) {
            cout << connected[i] << "\t";
        }
        //the last item print \n
        cout << connected[connected.size() - 1] << "\n";
    }
    //user enter "exit"
    cout << "USAGE: <node> or 'exit' to terminate\n";
}

