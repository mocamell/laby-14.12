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

void insertNode(int key, string data) {
    Node* newNode = new Node();
    newNode->key = key;
    newNode->data = data;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode; //jak nic nie ma, stworzy pierszy wezel
    }
    else { 
        lastAdded->next = newNode;

    }
        
        lastAdded = newNode;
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
            if(ele->next== elementToRemove) {
                ele->next = nullptr;
                delete elementToRemove;
				lastAdded = ele;
                break;

			}
		}

    }
    else(head!= elementToRemove && elementToRemove->next != nullptr) {
        Node* elem = head;
        while (elem->next != elementToRemove) {
            elem = elem->next;
            if (elem->next == elementToRemove) {
                elem->next = elementToRemove->next;
                delete elementToRemove;
                break;
            }
        }
	}

        
   
    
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
    int n;
    int key;
	string data;
	cout << "1. Dodaj nowy element do listy. " << endl;
	cout << "2. Usun element z listy. " << endl;
	cout << "3. Wyswietl cala liste. " << endl;
	cout << "9. Wyjdz z programu. " << endl;
	cout << "Co wybierasz? ";
	cin >> n;
    switch (n) {
    case 1:
        cout << "Enter key and data for node " <<  endl;
        cout << "Please write integer number: ";
        cin >> key;
        cout << "Please write any string: ";
        cin >> data;
        insertNode(key, data);
        break;
    case 2:
        displayList();
         Node* elementToRemove;
        int n;
        cout << "Podaj numer elementu który chcesz usunąć: ";
        cin >> n;
        Node* tem = head;
		for (int i = 1; tem != nullptr; i++) {
            if(i==n) {
                elementToRemove = tem;
                DeleteElement(elementToRemove);
                break;
			}
            tem = tem->next;
        }
       
        break;
    case 3:
        cout << "The entire list:" << endl;
        displayList();
		break;
    case 9:
        return 0;
    default:
		cout << "Wybrałeś zły numer !" << endl;
    }
}

