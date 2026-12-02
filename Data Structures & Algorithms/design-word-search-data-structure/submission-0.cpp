class Node{
public:
    unordered_map<char, Node*> children;
    bool endOfWord;
    Node(){
        endOfWord = false;
    }
};

class WordDictionary {
private:
    Node* root;

    bool searchHelper(Node* root, int idx, string word){
        if(root == nullptr){
            return false;
        }
        
        Node* temp = root;
        for(int i=idx; i<word.size(); i++){
            char c = word[i];
            if(c == '.'){
                for(auto const child : temp -> children){
                    if(child.second != nullptr && searchHelper(child.second, i+1, word)){
                        return true;
                    }
                }
                return false;
            }
            else{
                if(temp -> children[word[i]] == nullptr){
                    return false;
                }
                temp = temp -> children[word[i]];
            }
        }
        return temp -> endOfWord;
    }

public:
    WordDictionary() {
        root = new Node();
    }
    
    void addWord(string word) {
        Node* temp = root;
        for(int i=0; i<word.size(); i++){
            if(temp -> children.count(word[i]) == 0){
                temp -> children[word[i]] = new Node();
            }
            temp = temp -> children[word[i]];
        }
        temp -> endOfWord = true;
    }
    
    bool search(string word) {
        return searchHelper(root, 0, word);
    }
};
