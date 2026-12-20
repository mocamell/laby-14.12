#include <iostream>
using namespace std;

void insertNode(int key, string data);
void displayList();


struct Node { //kod 9_01
    int key = -1;
    string data = "";
    Node* next = nullptr;
};

Node* head = nullptr; //globalny wskaznik zawsze pokazujacy pierszy wezel
Node* lastAdded = nullptr;
Node* elementToRemove = nullptr;
void DeleteElement(Node* elementToRemove);
void Stats();
void reverseList();
void WyswietlDane(int key);
void deleteAll(int key);
Node* findNode(int key);
Node* copyList(Node* sourceHead);
void pokazliste(Node* copiedHead);

void editElement(Node* elementToEdit, int newKey, string newData);
//Zad 6
void insertNode(int key, string data) {
    Node* newNode = new Node();
    newNode->key = key;
    newNode->data = data;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode; //jak nic nie ma, stworzy pierszy wezel
        lastAdded = newNode;
        return;
    }
    if (key < head->key) {
        newNode->next = head;
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next != nullptr && temp->next->key <= key) {
        temp = temp->next;
    }
    newNode->next = temp->next;
    temp->next = newNode;
    if (newNode->next == nullptr) {
        lastAdded = newNode;
    }
}



void displayList() {
    Node* temp = head;
    while (temp != nullptr) {
        cout << "Key: " << temp->key << ", Data: " << temp->data << endl;
        temp = temp->next;
    }
}

void DeleteElement(Node* elementToRemove) {
    if (elementToRemove == head && elementToRemove->next == nullptr) {
        head = nullptr;
        lastAdded = nullptr;
        delete elementToRemove;
    }
    else if (head == elementToRemove && elementToRemove->next != nullptr) {
        head = head->next;
		delete elementToRemove;
    }
    else if ( head!=elementToRemove && elementToRemove->next == nullptr) {
        Node* ele =head;
        while (ele->next != elementToRemove) {
            ele = ele->next;
           }
        if(ele->next== elementToRemove) {
                ele->next = nullptr;
                delete elementToRemove;
				lastAdded = ele;
               

			}

    }
    else if(head!= elementToRemove && elementToRemove->next != nullptr) {
        Node* elem = head;
        while (elem->next != elementToRemove) {
            elem = elem->next;
        }
            if (elem->next == elementToRemove) {
                elem->next = elementToRemove->next;
                delete elementToRemove;
                
            }
        
	}
}

void editElement(Node* elementToEdit, int newKey, string newData) {
    elementToEdit->key = newKey;
    elementToEdit->data = newData;
    cout << "Element został zaktualizowany!" << endl;
}

int main() {

    //Zad1
    /*
    int n, key;
    string data;
    cout << "Enter the number of nodes: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter key and data for node " << i + 1 << ": " << endl;
        cout << "Please write integer number: ";
        cin >> key;
        cout << "Please write any string: ";
        cin >> data;
        insertNode(key, data);
    }

    cout << "The entire list:" << endl;
    displayList();
    */
    //Zad2
    Node* copiedHead = nullptr;
    int n;
    int key;
	string data;
    while (1) {
	cout << "1. Dodaj nowy element do listy. " << endl;
	cout << "2. Usun element z listy. " << endl;
	cout << "3. Wyswietl cala liste. " << endl;
    cout << "4. Zmodyfikuj element. " << endl;
    cout << "5. Statystyki. " << endl;
    cout << "6. Znajdz element. " << endl;
    cout << "7. Usun wybrane elementy" << endl;
    cout << "8. Odwroc kolejnosc listy. " << endl;
	cout << "9. Wyjdz z programu. " << endl;
    cout << "10. Skopiuj liste. " << endl;
	cout << "Co wybierasz? ";
	cin >> n;
   
    switch (n) {
    case 1:
        cout << "Enter key and data for node " << endl;
        cout << "Please write integer number: ";
        cin >> key;
        cout << "Please write any string: ";
        cin >> data;
        insertNode(key, data);
        break;
    case 2: {
        displayList();
        Node* elementToRemove;
        int numer;
        cout << "Podaj numer elementu ktory chcesz usunac: ";
        cin >> numer;
        Node* tem = head;
        for (int i = 1; tem != nullptr; i++) {
            if (i == numer) {
                elementToRemove = tem;
                DeleteElement(elementToRemove);
                break;
            }
            tem = tem->next;
        }

        break;
    }
    case 3:
        cout << "The entire first list:" << endl;
        displayList();
        cout << "Copied list: " << endl;
        pokazliste(copiedHead);
        break;
    case 4:{
        displayList();
        int numer;
        cout << "Podaj numer elementu ktory chcesz edytowac: ";
        cin >> numer;
        Node* ten = head;
        Node* elementToEdit = nullptr;
        for (int i = 1; ten != nullptr; i++) {
            if (i == numer) {
                elementToEdit = ten;
                break;
            }
            ten = ten->next;
        }
        if (elementToEdit != nullptr) {
            int newKey;
            string newData;
            cout << "Podaj nowa wartosc key (liczba calkowita)";
            cin >> newKey;
            cout << "Podaj nowa wartosc data (tekst)";
            cin >> newData;
            editElement(elementToEdit, newKey, newData);

        }
        else {
            cout << "Nie ma elementu o takim numerze! " << endl;
        }
        break;
    }
    case 5: 
        Stats();
        break;
    case 6:
        cout << "Podaj key elementu ktory chcesz znalezc: ";
        cin >> key;
        findNode(key);
        WyswietlDane(key);
        break;
    case 7:
        cout << "Podaj key elementow ktore chcesz usunac: ";
        cin >> key;
        deleteAll(key);
        break;
    case 8:
        reverseList();
        displayList();
        break;
        case 9:
            return 0;
        case 10:
           copiedHead= copyList(head);
            break;

     default:
            cout << "Wybrales zly numer !" << endl;
        }
    }
}
//Zad3 
void Stats() {
    Node* temp=head;
    int najm = head->key;
    int najw = head->key;
    int suma = 0;
    double srednia = 0;
    int liczba = 0;
    if (temp != nullptr) {
        for (int i = 1; temp != nullptr; i++) {
            liczba += 1;
            suma = suma + temp->key;
            if (temp->key > najw) {
                najw = temp->key;
            }
            if (temp->key < najm) {
                najm = temp->key;
            }
            temp = temp->next;
        }
    srednia = suma / liczba;
    cout << "Liczba elementow listy: " << liczba << endl;
    cout << "Suma wartosci key: " << suma << endl;
    cout << "Srednia arytmetyczna warosci pol key: " << srednia << endl;
    cout << "Najmniejsza wartosc: " << najm << endl;
    cout << "Najwieksza wartosc: " << najw << endl;
 }
    else {
        cout << "Lista jest pusta! " << endl;
    }
}
//Zad 5
Node* findNode(int key) {
    Node* act = head;
    while (act != nullptr) {
        if (act->key == key) {
            return act;
        }
        act = act->next;
    }
    return nullptr;
}
void WyswietlDane(int key) {
    Node* found = findNode(key);
    if (found == nullptr) {
        cout << "Brak elementu o poszukiwanym kluczu! " << endl;
    }
    else {
        cout << "Znaleziono element: key: " << found->key << " data: " << found->data << " adres: " << found << endl;
    }
}
//Zad 7
void deleteAll(int key) {
    while (head != nullptr && head->key == key) {
        Node* toDelete = head;
        head = head->next;
        delete toDelete;
    }
    if (head == nullptr) {
        lastAdded = nullptr;
        return;
    }
    Node* temp = head;
    while (temp->next != nullptr) {
        if (temp->next->key == key) {
            Node* toDelete = temp->next;
            temp->next = toDelete->next;
            delete toDelete;
        }
        else {
            temp = temp->next;
        }
    }
    lastAdded = temp;
}
//Zad 8
void reverseList() {
    if (head == nullptr || head->next == nullptr) {
        return;
    }
    lastAdded = head;
    Node* pop = nullptr;
    Node* akt = head;
    while (akt != nullptr) {
        Node* nextNode = akt->next;
        akt->next = pop;
        pop = akt;
        akt = nextNode;
    }
    head = pop;
}
//Zad9
Node* copyList(Node* sourceHead) {
    if (sourceHead == nullptr) {
        return nullptr;
    }
    Node* newHead = new Node();
    newHead->key = sourceHead->key;
    newHead->data = sourceHead->data;
    newHead->next = nullptr;
    Node* newend = newHead;
    Node* aktsource = sourceHead->next;
    while (aktsource!= nullptr) {
        Node* newNode = new Node();
        newNode->key = aktsource->key;
        newNode->data = aktsource->data;
        newNode->next = nullptr;
        newend->next = newNode;
        newend = newNode;
        aktsource = aktsource->next;
    }
    return newHead;
   }
void pokazliste(Node* copiedHead) {
    if (copiedHead == nullptr) {
        cout << "Skopiowana lista jest pusta! " << endl;
    }
    Node* temp = copiedHead;
    while (temp != nullptr) {
        cout << "Key: " << temp->key << " Data: " << temp->data << endl;
        temp = temp -> next;
    }
}