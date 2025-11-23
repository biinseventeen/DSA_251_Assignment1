#include "VectorStore.h"

// ----------------- ArrayList Implementation -----------------

template <class T>
ArrayList<T>::ArrayList(int initCapacity) {
    // TODO
    T* newData = new T[initCapacity];
    capacity = initCapacity;
    count = 0;
    data = newData;
}

template <class T>
ArrayList<T>::ArrayList(const ArrayList<T>& other) {
    // TODO
    count = other.size();
    capacity = other.capacity;
    T* newdata = new T[capacity];
    for (int i = 0; i<count; i++)
    {
        newdata[i] = other.data[i];
    }
    data = newdata;
}   

template <class T>
ArrayList<T>::~ArrayList() {
    // TODO
    delete[] data;
}

// TODO: implement other methods of ArrayList

template <class T>
void ArrayList<T>::ensureCapacity(int cap)
{
    if (capacity < cap)
    {
        capacity = capacity * 1.5;
        T* tmp = new T [capacity];
        for (int i = 0; i<count; i++)
        {
            tmp[i] = data[i];
        }
        delete []data;
        data = tmp;
    }
}

template <class T>
ArrayList<T>& ArrayList<T>::operator=(const ArrayList<T>& other)
{
    if (this == &other) return *this;

    T* newdata = new T [other.capacity];
    for (int i = 0; i<other.count; i++)
    {
        newdata[i] = other.data[i];
    }
    delete []data;
    data = newdata;
    count = other.count;
    capacity = other.capacity;
    return *this;
}


template <class T>
void ArrayList<T>::add(T e) {
    /* Insert an element into the end of the array. */
    ensureCapacity(count+1);
    data[count++] = e;
}

template <class T>
void ArrayList<T> :: add(int index, T e)
{
    this->ensureCapacity(count+1);
    if (index > count || index < 0)
        throw std::out_of_range("Index is invalid!");
    for (int i = count; i> index; i--)
    {
        data[i] = data[i-1];
    }
    data[index] = e;
    count++;
}

template<class T>
T ArrayList<T>::removeAt(int index)
{
    T tmp = data[index];
    for (int i = index+1; i<count; i++)
    {
        data[i-1] = data[i];
    }
    data[count-1] = T(); 
    count--;
    return tmp;
}

template<class T>
bool ArrayList<T>::empty() const
{
    return (count==0);
}

template<class T>
int ArrayList<T>::size() const
{
    return count;
}

template <class T>
void ArrayList<T>::clear()
{
    delete[] data;
    count = 0;
    capacity = 10;
    data = new T [capacity];
}

template<class T>
T& ArrayList<T>::get(int index)
{
    if (index >=count || index<0) throw std::out_of_range("Index is invalid!");
    return data[index];
}

template<class T>
T& ArrayList<T>::get(int index) const
{
    if (index >=count || index<0) throw std::out_of_range("Index is invalid!");
    return data[index];
}

template<class T>
void ArrayList<T>::set(int index, T e)
{
    if (index >= count || index <0) throw std::out_of_range("Index is invalid!");
    else
    {
        data[index] = e;
    }
}

template<class T>
int ArrayList<T>::indexOf(T item) const
{
    for (int i = 0; i<count; i++)
    {
        if (data[i] == item) return i;
    }
    return -1;
}

template <class T>
bool ArrayList<T>::contains(T item) const
{
    for (int i = 0; i<count; i++)
    {
        if (data[i] == item) return true;
    }
    return false;
}

template <class T>
string ArrayList<T>::toString(string (*item2str)(T&)) const
{
    std::ostringstream s;
    s << "[";
    for (int i = 0; i<count; i++)
    {
        if (i) s<<", ";
        if (item2str) s<<item2str(data[i]);
        else s<<data[i];
    }
    s<<"]";
    return s.str();
}

template <class T>
typename ArrayList<T>::Iterator ArrayList<T>::begin()
{
    return Iterator(this, 0);
}

template <class T>
typename ArrayList<T>::Iterator ArrayList<T>::end()
{
    return Iterator(this, count);
}

// ----------------- Iterator of ArrayList Implementation -----------------
template <class T>
ArrayList<T>::Iterator::Iterator(ArrayList<T>* pList, int index)
    {
    // TODO
    if (pList == nullptr || index<0 || index > pList->size())
        throw std::out_of_range("Index is invalid!");
    this->pList = pList;
    this->cursor = index;
}

// TODO: implement other methods of ArrayList::Iterator
template <class T>
typename ArrayList<T>::Iterator& ArrayList<T>::Iterator::operator=(const ArrayList<T>::Iterator& other)
{
    if (this != &other)
    {
    this->pList = other.pList;
    cursor = other.cursor;
    }
    return *this;
}

template <class T>
T& ArrayList<T>::Iterator::operator*()
{
    if (cursor < 0 || cursor >= pList->size() || pList == nullptr)
        throw std::out_of_range("Iterator is out of range!");
    else return pList->data[cursor];
}

template <class T>
bool ArrayList<T>::Iterator::operator!=(const Iterator& other) const
{
    if (pList != other.pList || cursor != other.cursor) return true;
    return false;
}

template <class T>
typename ArrayList<T>::Iterator& ArrayList<T>::Iterator::operator++()
{
    if (cursor >= pList->size() || pList == nullptr )
        throw std::out_of_range("Iterator cannot advance past end!");
    cursor++;
    return *this;
}

template <class T>
typename ArrayList<T>::Iterator ArrayList<T>::Iterator::operator++(int)
{
    if (cursor >= pList->size() || pList == nullptr )
        throw std::out_of_range("Iterator cannot advance past end!");
    Iterator tmp = *this;
    cursor++;
    return tmp;
}


template <class T>
typename ArrayList<T>::Iterator& ArrayList<T>::Iterator::operator--()
{
    if (cursor ==0 || pList == nullptr)
        throw std::out_of_range("Iterator cannot move before begin!");
    cursor--;
    return *this;
}

template <class T>
typename ArrayList<T>::Iterator ArrayList<T>::Iterator::operator--(int)
{
    if (cursor == 0 || pList == nullptr)
        throw std::out_of_range("Iterator cannot move before begin!");
    Iterator tmp = *this;
    cursor--;
    return tmp;
}

// ----------------- SinglyLinkedList Implementation -----------------
template <class T>
SinglyLinkedList<T>::SinglyLinkedList():
    head(nullptr), tail(nullptr), count(0)
{
    // TODO
}   

template <class T>
SinglyLinkedList<T>::~SinglyLinkedList()
{
    // TODO
    clear();
}   

// TODO: implement other methods of SinglyLinkedList
template <class T>
void SinglyLinkedList<T>::add(T e)
{
    Node* node = new Node(e, nullptr);

    if (tail == nullptr)
    {
        head = tail = node;
    }
    else
    {
        tail->next = node;
        tail = node;
    }
    count++;
}

template <class T>
void SinglyLinkedList<T>::add(int index, T e)
{
   if (index < 0 || index > this->size())
        throw std::out_of_range("Index is invalid!");
    if (index == 0) { 
        
        Node* node = new Node(e, head);
        head = node;
        if (count == 0) tail = node; 
    }
    else if (index == count) {
        
        Node* node = new Node(e, nullptr);
        tail->next = node;
        tail = node;
    }
    else {
       
        Node* prev = head;
        for (int i = 0; i < index - 1; i++) {
            prev = prev->next;
        }
        Node* node = new Node(e, prev->next);
        prev->next = node;
    }
    count++;
}

template <class T>
T SinglyLinkedList<T>::removeAt(int index)
{
    if (index < 0 || index > count - 1)
        throw std::out_of_range("Index is invalid!");
    
    if (index == 0)
    {
        Node* toDelete = head;
        T res = toDelete->data;
        head = head->next;
        count--;
        delete toDelete;
        return res;
    }

    int c = 0;
    Node* cur = head;
    while (c < index - 1)
    {
        cur = cur->next;
        c++;
    }
    T dummy = cur->next->data;
    Node* toDelete = cur->next;
    if (cur->next->next) cur->next = cur->next->next;
    else
    {
        cur->next = nullptr;
        tail = cur;
    }
    delete toDelete;
    count--;
    return dummy;
}

template <class T>
bool SinglyLinkedList<T>::removeItem(T item)
{
    if (head == nullptr) return false;
    Node* cur = head;
    if (head->data == item)
    {
        Node* toDelete = head;
        head = head->next;
        delete toDelete;
        count--;
        if (head == nullptr)
            tail = nullptr;
        return true;
    }
    
    while (cur->next)
    {
        if (cur->next->data == item)
        {
            Node* toDelete = cur->next;
            cur->next = cur->next->next;
            if (cur->next == nullptr) tail = cur;
            delete toDelete;
            count--;
            return true;
        }
        cur = cur->next;
    }
    return false;
}

template <class T>
bool SinglyLinkedList<T>::empty() const
{
    if (head == nullptr) return true;
    return false;
}

template <class T>
int SinglyLinkedList<T>::size() const
{
    if (head) return count;
    return 0;
}

template <class T>
void SinglyLinkedList<T>::clear()
{
    Node* cur = head;
    for (int i = 0; i < this->count ; i++){
        Node* deleteNode = cur;
        cur = cur->next;
        delete deleteNode;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}

template <class T>
T& SinglyLinkedList<T>::get(int index)
{
    if (index < 0 || index > this->size())
        throw std::out_of_range("Index is invalid!");

    int c = 0;
    Node* cur = head;
    while (c < index)
    {
        cur = cur->next;
        c++;
    }
    return cur->data;
}

template <class T>
T& SinglyLinkedList<T>::get(int index) const
{
    if (index < 0 || index > this->size())
        throw std::out_of_range("Index is invalid!");

    int c = 0;
    Node* cur = head;
    while (c < index)
    {
        cur = cur->next;
        c++;
    }
    return cur->data;
}

template <class T>
int SinglyLinkedList<T>::indexOf(T item) const
{
    int rs = 0;
    Node* cur = head;
    while (cur)
    {
        if (cur->data == item) return rs;
        else
        {
            cur = cur->next;
            rs++;
        }
    }
    return -1;
}

template <class T>
bool SinglyLinkedList<T>::contains(T item) const
{
    Node* cur = head;
    while (cur)
    {
        if (cur->data == item) return true;
        else cur = cur->next;
    }
    return false;
}

template <class T>
string SinglyLinkedList<T>::toString(string (*item2str)(T&)) const
{
    std::ostringstream s;
    Node* cur = head;
    for (int i = 0; i < count; ++i)
    {
        if (i) s << "->";         
        s << "[";                 
        if (item2str) s << item2str(cur->data);
        else s << cur->data;        
        s << "]";
        cur = cur->next;                
    }
    return s.str();
}

template <class T>
typename SinglyLinkedList<T>::Iterator SinglyLinkedList<T>::begin()
{
    return Iterator(head);
}

template <class T>
typename SinglyLinkedList<T>::Iterator SinglyLinkedList<T>::end()
{
    return Iterator(nullptr);
}

// ----------------- Iterator of SinglyLinkedList Implementation -----------------
template <class T>
SinglyLinkedList<T>::Iterator::Iterator(Node* node) : current(node)
{
    // TODO
}   

template <class T>
typename SinglyLinkedList<T>::Iterator& SinglyLinkedList<T>::Iterator::operator=(const SinglyLinkedList<T>::Iterator& other)
{
    if (this != &other)
    {
        this->current = other.current;
    }
    return *this;
}

// TODO: implement other methods of SinglyLinkedList::Iterator
template <class T>
T& SinglyLinkedList<T>::Iterator::operator*()
{
    if (current == nullptr)
        throw std::out_of_range("Iterator is out of range!");
    else
        return current->data;
}

template <class T>
bool SinglyLinkedList<T>::Iterator::operator!=(const Iterator& other) const
{
    if (this->current != other.current) return true;

    return false;
}

template <class T>
typename SinglyLinkedList<T>::Iterator& SinglyLinkedList<T>::Iterator::operator++()
{
    if (!current)
        throw std::out_of_range("Iterator cannot advance past end!");
    else
    {
        current = current->next;
    }
    return *this;
}

template <class T>
typename SinglyLinkedList<T>::Iterator SinglyLinkedList<T>::Iterator::operator++(int)
{
    if (!current)
        throw std::out_of_range("Iterator cannot advance past end!");
    else
    {
        Iterator tmp = *this;
        current = current->next;
        return tmp;
    }
}
// ----------------- VectorStore Implementation -----------------
VectorStore::VectorRecord::VectorRecord(int id, const string& rawText, SinglyLinkedList<float>* vector):
    id(id), rawText(rawText), rawLength(rawText.length()), vector(vector)
{

}

VectorStore::VectorStore(int dimension, EmbedFn embeddingFunction) 
{
    // TODO
    this->dimension = dimension;
    this->count = 0;
    this->embeddingFunction = embeddingFunction;
    records = ArrayList<VectorRecord*>();
}

int VectorStore::size() const
{
    return count;
}

VectorStore::~VectorStore() {
    // TODO
    for (auto it = records.begin(); it != records.end(); ++it)
    {
        VectorRecord* record = *it;
        if (record)
        {
            delete record->vector;
            delete record;
        }
    }
    records.clear();
}

bool VectorStore::empty() const
{
    return (count==0);
}

// TODO: implement other methods of VectorStore
void VectorStore::clear()
{
    for (auto it = records.begin(); it != records.end(); ++it)
    {
        VectorRecord* record = *it;
        if (record)
        {
            delete record->vector;
            delete record;
        }
    }
    records.clear();
    count = 0;
}

SinglyLinkedList<float>* VectorStore::preprocessing(string rawText)
{
    SinglyLinkedList<float>* vector = nullptr;
    if (!embeddingFunction)
    {
        vector = new SinglyLinkedList<float>();
    }
    else
    {
        vector = embeddingFunction(rawText);
        if (!vector)
        {
            vector = new SinglyLinkedList<float>();
        }
    }
    while (vector->size() > dimension)
    {
        vector->removeAt(vector->size()-1);
    }
    while (vector->size() < dimension)
    {
        vector->add(0.0);
    }
    return vector;
}

void VectorStore::addText(string rawText)
{
    SinglyLinkedList<float>* vector = preprocessing(rawText);

    int newId = 0;
    for (int i = 0; i <count; i++)
    {
        VectorRecord* record = records.get(i);
        int tmp = record->id;
        if (tmp > newId) newId = tmp;
    }
    VectorRecord* record = new VectorRecord(newId + 1, rawText, vector);
    record->rawLength = rawText.length();
    records.add(record);
    count++;   
}

SinglyLinkedList<float>& VectorStore::getVector(int index)
{
    if (index < 0 || index >= count)
        throw std::out_of_range("Index is invalid!");
    else
    {
        VectorRecord* record = records.get(index);
        return *record->vector;
    }
}

string VectorStore::getRawText(int index) const
{
    if (index < 0 || index >= count)
        throw std::out_of_range("Index is invalid!");
    else
    {
        VectorRecord* record = records.get(index);
        return record->rawText;
    }
}

int VectorStore::getId(int index) const
{
    if (index < 0 || index >= count)
        throw std::out_of_range("Index is invalid!");
    else
    {
        VectorRecord* record = records.get(index);
        return record->id;
    }
}

bool VectorStore::removeAt(int index)
{
    if (index < 0 || index >= count)
        throw std::out_of_range("Index is invalid!");
    else
    {
        VectorRecord* record = records.get(index);
        if (record != nullptr)
        {
            if (record->vector != nullptr)
            {
                delete record->vector;
                record->vector = nullptr;
            }
            delete record;
            record = nullptr;
        }
        records.removeAt(index);
        count--;
        return true;
    }
}

bool VectorStore::updateText(int index, string newRawText)
{
    if (index < 0 || index >= count)
        throw std::out_of_range("Index is invalid!");
    else
    {
        VectorRecord* record = records.get(index);
        if (record != nullptr)
        {
        record->vector = embeddingFunction(newRawText);
        record->rawText = newRawText;
        record->rawLength = newRawText.length();
        }
        return true;
    }
}

void VectorStore::setEmbeddingFunction(EmbedFn newEmbeddingFunction)
{
    if (embeddingFunction == newEmbeddingFunction)
    {
        return;
    }
    else embeddingFunction = newEmbeddingFunction;
}

void VectorStore::forEach(void (*action)(SinglyLinkedList<float>&, int, string&))
{
    for (int i = 0; i < this->count; i++)
    {
        VectorRecord* record = records.get(i);
        if (record == nullptr || record->vector==nullptr)
            continue;
        action(*(record->vector), record->rawLength, record->rawText);
    }
}

double VectorStore::cosineSimilarity(const SinglyLinkedList<float>& v1, const SinglyLinkedList<float>& v2) const
{
    double v1val = 0, v2val = 0;
    double upper = 0;
    for (int i = 0; i < dimension; i++)
    {
        float div1 = v1.get(i);
        float div2 = v2.get(i);
        v1val += (div1*div1);
        v2val += (div2*div2);
        upper += (div1*div2);
    }
    double result = upper / (abs(sqrt(v1val)) * abs(sqrt(v2val)));
    return result;
}

double VectorStore::l1Distance(const SinglyLinkedList<float>& v1,
                      const SinglyLinkedList<float>& v2) const
{
    double result = 0;
    for (int i = 0; i < dimension; i++)
    {
        result += abs(v1.get(i) - v2.get(i));
    }
    return result;
}

double VectorStore::l2Distance(const SinglyLinkedList<float>& v1,
                      const SinglyLinkedList<float>& v2) const
{
    double result = 0;
    for (int i = 0; i < dimension; i++)
    {
        result += pow((v1.get(i) - v2.get(i)), 2);
    }
    return sqrt(result);
}

int VectorStore::findNearest(const SinglyLinkedList<float>& query, const string& metric) const
{
    int result = 0;
    VectorRecord* record = records.get(0);
    double compare;    
    if (metric == "cosine")
    {
        compare = cosineSimilarity(*record->vector, query);
        for (int i = 1; i < count; i++)
        {
            record = records.get(i);
            double tmp = cosineSimilarity(*record->vector, query);
            if (tmp > compare)
            {
                compare = tmp;
                result = i;
            }
        }
        return result;
    }

    else if (metric == "euclidean")
    {
        compare = l2Distance(*record->vector, query);
        for (int i = 1; i < count; i++)
        {
            VectorRecord* record = records.get(i);
            double tmp = l2Distance(*record->vector, query);
            if (tmp < compare)
            {
                compare = tmp;
                result = i;
            }
        }
        return result;
    }

    else if (metric == "manhattan")
    {
        compare = l1Distance(*record->vector, query);
        for (int i = 1; i < count; i++)
        {
            VectorRecord* record = records.get(i);
            double tmp = l1Distance(*record->vector, query);
            if (tmp < compare)
            {
                compare = tmp;
                result = i;
            }
        }
        return result;
    }

    else throw invalid_metric();
}

int VectorStore::partition(double distance[], int indices[], int l, int r, bool isCosine) const
{
    double pivot = distance[r];
    int pivotIndex = indices[r];
    int i = l - 1;
    for (int j = l; j <= r - 1; ++j) {
        bool compare = (isCosine && distance[j] > pivot) || (!isCosine && distance[j] < pivot);
        if (compare || (fabs(distance[j] - pivot) < 1e-9 && indices[j] < pivotIndex)) {
            ++i;
            swap(distance[i], distance[j]);
            swap(indices[i], indices[j]);
        }
    }
    swap(distance[i + 1], distance[r]);
    swap(indices[i + 1], indices[r]);
    return i + 1;
}

void VectorStore::quickSort(double distance[], int indices[], int l, int r, bool isCosine) const
{
    if (l < r)
    {
        int pivot = partition(distance, indices, l, r, isCosine);
        quickSort(distance, indices, l, pivot-1, isCosine);
        quickSort(distance, indices, pivot+1, r, isCosine);
    }
}


int* VectorStore::topKNearest(const SinglyLinkedList<float>& query, int k, const string& metric) const
{
    if (metric != "cosine" && metric != "euclidean" && metric != "manhattan")
        throw invalid_metric();

    if (k < 0 || k > count)
        throw invalid_k_value();
    
    int* result = new int[k];
    int* indices = new int[count];
    double* distance = new double[count];
    for (int i = 0; i<count; i++)
    {
        indices[i] = i;
        VectorRecord* record = records.get(i);
        if (metric == "cosine")
            distance[i] = cosineSimilarity(*record->vector, query);
        else if (metric == "euclidean")
            distance[i] = l2Distance(*record->vector, query);
        else
            distance[i] = l1Distance(*record->vector, query);
    }
    //nlogn : quick sort
    bool cosine = (metric == "cosine");
    quickSort(distance, indices, 0, count-1, cosine);

    for (int i = 0; i<k; i++)
        result[i] = indices[i];

    delete []indices;
    delete []distance;

    return result;
   
}


// Explicit template instantiation for char, string, int, double, float, and Point

template class ArrayList<char>;
template class ArrayList<string>;
template class ArrayList<int>;
template class ArrayList<double>;
template class ArrayList<float>;
template class ArrayList<Point>;

template class SinglyLinkedList<char>;
template class SinglyLinkedList<string>;
template class SinglyLinkedList<int>;
template class SinglyLinkedList<double>;
template class SinglyLinkedList<float>;
template class SinglyLinkedList<Point>;

