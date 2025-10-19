#include <string>
#include <fstream>

using namespace std;

string readWords(string fileName) {
    ifstream myfile (fileName);
    string toReturn;
    if(myfile.is_open()) {
        while(myfile.good()) {
            string myline;
            getline(myfile, myline);
            toReturn += myline + "|";
        }
    }
    return toReturn;
}