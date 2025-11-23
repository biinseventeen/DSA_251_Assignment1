#include "VectorStore.h"

SinglyLinkedList<float>* dummyEmbedding(const string& text) {
    auto* vec = new SinglyLinkedList<float>();
    for (char c : text) {
        vec->add(static_cast<float>(c % 5));
    }
    return vec;
}

void test_007() {
    VectorStore store(5, dummyEmbedding);
    store.addText("cat");
    cout << "test_007: size = " << store.size() << endl;
}

void test_008() {
    VectorStore store(5, dummyEmbedding);
    store.addText("dog");
    cout << "test_008: rawText = " << store.getRawText(0) << endl;
}

int main() {
    // Student can use this main function to do some basic testing
    VectorStore store(5, dummyEmbedding);
    store.addText("cat");
    cout << "test_007: size = " << store.size() << endl;
    return 0;

}