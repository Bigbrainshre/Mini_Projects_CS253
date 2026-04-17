// Importing the important libraries I will be using
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <string>
#include <chrono>
#include <memory>
#include <cctype>
#include <stdexcept>




//For my own convinience
using namespace std;




//Defining template for the Classes made
template<class K, class V>







//Class Made to define the frequency of the words later to be used to answer quries
class FrequencyMap {

private:

    // We will be using K as int and V and long or unsigned int
    unordered_map<K, V> data;


public:

    //When the frequency is to incremented
    void increment(const K& key) {

        data[key]++;

    }



    // Returning the frequency value
    // Not changing the Key or the FrecuencyMap
    V get(const K& key) const {

        auto it = data.find(key);

        if (it == data.end()) return 0;

        return it->second;


    }



    //Returning a constant unordered_map to use this data later on
    const unordered_map<K,V>& getData() const {

        return data;

    }
};









// This class tracks the following thing --->
//     1) The ifstream of the file which is being read
//     2) The buffer size in bytes
//     3) The main buffer which stores the raw bytes

class BufferedFileReader {


private:

    // The data types stored in class
    ifstream file;
    size_t bufferSize;
    unique_ptr<char[]> buffer;



public:

    // constructor of the class
    BufferedFileReader(const string& path, size_t kb) {

        // If the buffer is out of bounds throw error else assign buffer
        if (kb < 256 || kb > 1024) throw runtime_error("Invalid buffer size");
        bufferSize = kb * 1024;

        // assigning the buffer
        buffer = make_unique<char[]>(bufferSize);
        file.open(path, ios::binary);

        //If file is invalid or cant be read or smth similar
        if (!file) throw runtime_error("Cannot open file");

    }


    //Checking if there is something left to read
    bool readChunk(string& out) {

        // If there is nothing to do
        if (!file.good()) return false;



        //Reading the file and reporting something has been read
        file.read(buffer.get(), bufferSize);

        streamsize bytes = file.gcount();

        if (bytes == 0) return false;

        out.assign(buffer.get(), bytes);

        return true;
    }
};






//Class for handling the words and the ends of the chunks
class Tokenizer {

public:


    void tokenize(const string& chunk, string& leftover, vector<string>& tokens) {

        //using the left over from the previous chunk
        string current = leftover;

        for (char c : chunk) {

            // word is to be continued
            if (isalnum(static_cast<unsigned char>(c))) {

                // since the word is case insesitive
                current += tolower(c);

            } 

            else {

                // to avoid the cases where the leftover doesny create empty words/tokens
                if (!current.empty()) {

                    tokens.push_back(current);
                    current.clear();

                }

            }
        }

        // Maining the extra that needs to be completes by the next chunk
        leftover = current;
    }



};






// Stores the different FrequencyMaps for each version
class VersionedIndexer {

private:

    unordered_map<string, FrequencyMap<string, size_t>> versions;


public:


    // the constructor for this class
    void buildIndex(const string& version, const string& path, size_t bufferKB) {

        // making a new file reader
        BufferedFileReader reader(path, bufferKB);

        // making a tokenizer
        Tokenizer tokenizer;

        // the chunk just read and the leftover from before
        string chunk, leftover;

        // the list of tokens
        vector<string> tokens;


        // While there is still things to read in the file
        while (reader.readChunk(chunk)) {

            tokens.clear();

            // finding the tokens in the chunk
            tokenizer.tokenize(chunk, leftover, tokens);

            // incrementing the frecuency of these words
            for (const string& t : tokens) {
                versions[version].increment(t);
            }

        }


        // this is the last word of the file in case if it doesnt end with a punctuation of a space
        if (!leftover.empty()) {
            versions[version].increment(leftover);
        }
    }



    // Calling the frequency of the word of a specific version
    size_t getWordCount(const string& version, const string& word) const {

        auto it = versions.find(version);

        // if there exists no such version
        if (it == versions.end()) throw runtime_error("Version not found");

        //BUling the case insesitive word
        string w;
        for (char c : word) w += tolower(c);


        // calling the value
        return it->second.get(w);
    }


    // Returning top K elements with the highest frequency
    vector<pair<string,size_t>> getTopK(const string& version, size_t k) const {

        auto it = versions.find(version);

        // If there exists no such version
        if (it == versions.end()) throw runtime_error("Version not found");

        //To convert this unordered_map into a vector
        vector<pair<string,size_t>> vec(it->second.getData().begin(), it->second.getData().end());

        // sorting using a custom compare function
        sort(vec.begin(), vec.end(), [](auto& a, auto& b){

            // if both frecuency are equal we can say the bigger string has the better pair
            if (a.second == b.second) return a.first < b.first;

            // conparing frequency as priority
            return a.second > b.second;
        });

        // if there are more than k elements 
        if (k < vec.size()) vec.resize(k);

        // If there are less a vector of size less than 10 will be returned
        return vec;
    }
};





// Creating a class for the query
class Query {

public:

    //Pure virtual function
    virtual void execute() = 0;

    // Destructor
    virtual ~Query() {}

};



// getting the answer for certain word
class WordQuery : public Query {

// The input data for the query    
private:

    VersionedIndexer& indexer;
    string version;
    string word;

public:

    // Constructor
    WordQuery(VersionedIndexer& idx, const string& v, const string& w)
        : indexer(idx), version(v), word(w) {}


    // Running the program for the answer
    // Also overloading
    void execute() {

        size_t count = indexer.getWordCount(version, word);

        cout << "Version: " << version << endl;

        cout << "Word: " << word << endl;

        cout << "Count: " << count << endl;

    }
};





// Returning the difference elements
class DiffQuery : public Query {

// inputs for query
private:
    VersionedIndexer& indexer;
    string v1, v2, word;


public:

    // constructor 
    DiffQuery(VersionedIndexer& idx, const string& a, const string& b, const string& w)
        : indexer(idx), v1(a), v2(b), word(w) {}


    //running the query
    //Also overloading
    void execute() {

        size_t c1 = indexer.getWordCount(v1, word);

        size_t c2 = indexer.getWordCount(v2, word);

        long long diff = (long long)(c2) - (long long)(c1);

        cout << "Version1: " << v1 << endl;

        cout << "Version2: " << v2 << endl;

        cout << "Word: " << word << endl;

        cout << "Difference: " << diff << endl;

    }
};






// query for top 10 elements
class TopKQuery : public Query {

// inputs for the query
private:
    VersionedIndexer& indexer;
    string version;
    size_t k;


public:

    // Contrustor
    TopKQuery(VersionedIndexer& idx, const string& v, size_t top)
        : indexer(idx), version(v), k(top) {}

    // running the query
    //Also Overloading
    void execute(){

        auto result = indexer.getTopK(version, k);

        cout << "Version: " << version << endl;

        cout << "Top " << k << " words:" << endl;

        for (auto& p : result) {
            cout << p.first << " " << p.second << endl;
        }

    }
};










int main(int argc, char* argv[]) {

    try {

        // Initializing the variable
        string file, file1, file2;
        string version, version1, version2;
        string queryType, word;
        size_t bufferKB = 0;
        size_t topK = 0;


        // putting values to the variable
        for (int i = 1; i < argc; ++i) {
            string arg = argv[i];
            if (arg == "--file") file = argv[++i];
            else if (arg == "--file1") file1 = argv[++i];
            else if (arg == "--file2") file2 = argv[++i];
            else if (arg == "--version") version = argv[++i];
            else if (arg == "--version1") version1 = argv[++i];
            else if (arg == "--version2") version2 = argv[++i];
            else if (arg == "--buffer") bufferKB = stoul(argv[++i]);
            else if (arg == "--query") queryType = argv[++i];
            else if (arg == "--word") word = argv[++i];
            else if (arg == "--top") topK = stoul(argv[++i]);
        }



        auto start = chrono::high_resolution_clock::now();

        VersionedIndexer indexer;
        unique_ptr<Query> query;

        if (queryType == "word") {

            indexer.buildIndex(version, file, bufferKB);

            query = make_unique<WordQuery>(indexer, version, word);

        } 
        else if (queryType == "top") {

            indexer.buildIndex(version, file, bufferKB);

            query = make_unique<TopKQuery>(indexer, version, topK);

        } 
        else if (queryType == "diff") {

            indexer.buildIndex(version1, file1, bufferKB);

            indexer.buildIndex(version2, file2, bufferKB);

            query = make_unique<DiffQuery>(indexer, version1, version2, word);

        } 
        else {

            throw runtime_error("Invalid query type");

        }

        query->execute();

        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double> elapsed = end - start;

        cout << "Buffer Size (KB): " << bufferKB << endl;
        
        cout << "Execution Time (s): " << elapsed.count() << endl;

    } 

    // if the try doesnt work and throws an exception along the way
    catch (exception& e) {
        cout << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;

}