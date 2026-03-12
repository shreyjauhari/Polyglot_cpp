#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {

    if(argc < 2){
        cout << "Usage: parser <inputfile>\n";
        return 1;
    }

    ifstream input(argv[1]);
    if(!input){
        cout << "Cannot open input file\n";
        return 1;
    }

    ofstream cppOut("generated.cpp");

    // headers for generated program
    cppOut << "#include<iostream>\n";
    cppOut << "#include<cstdlib>\n";
    cppOut << "using namespace std;\n";

    string line;
    bool inPython = false;
    int pyCount = 0;
    ofstream pyFile;

    while(getline(input, line)) {

        // start python block
        if(!inPython && line.find("python@@{") != string::npos) {

            inPython = true;
            pyCount++;

            string pyFileName = "temp_py_" + to_string(pyCount) + ".py";
            pyFile.open(pyFileName);

            cppOut << "system(\"python " << pyFileName << "\");\n";

            continue;
        }

        // end python block
        if(inPython && line.find("}") != string::npos) {

            inPython = false;
            pyFile.close();
            continue;
        }

        if(inPython) {

            // remove leading indentation
            while(!line.empty() && (line[0]==' ' || line[0]=='\t'))
                line.erase(0,1);

            pyFile << line << endl;
        }
        else {
            cppOut << line << endl;
        }
    }

    input.close();
    cppOut.close();

    cout << "Parsing completed.\n";
}