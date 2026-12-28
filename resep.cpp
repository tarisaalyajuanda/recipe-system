#include "resep.h"
#include <limits>

void clearCin() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

adrRecipe createRecipe() {
    adrRecipe p = new recipe;
    p->firstIngredient = nullptr;
    p->next = nullptr;
    return p;
}

adrRecipe findRecipe(adrRecipe firstRecipe, string id) {
    adrRecipe p = firstRecipe;
    while (p != nullptr) {
        if (p->id == id) return p;
        p = p->next;
    }
    return nullptr;
}

bool insertRecipe(adrRecipe &firstRecipe, adrRecipe p) {
    if (p == nullptr || findRecipe(firstRecipe, p->id) != nullptr) return false;
    if (firstRecipe == nullptr) {
        firstRecipe = p;
    } else {
        adrRecipe q = firstRecipe;
        while (q->next != nullptr) q = q->next;
        q->next = p;
    }
    return true;
}

void addRecipe(adrRecipe &firstRecipe) {
    adrRecipe p = createRecipe();
    int jumlah;

    cout << "\n=== ADD RECIPE ===\n";
    cout << "Recipe ID          : ";
    cin >> p->id;
    if (findRecipe(firstRecipe, p->id) != nullptr) {
        cout << "Recipe ID sudah digunakan!\n";
        delete p;
        return;
    }

    cout << "Jumlah Ingredient  : ";
    while (!(cin >> jumlah) || jumlah < 0) {
        clearCin();
        cout << "Masukkan angka >= 0: ";
    }

    cout << "Recipe Name        : ";
    cin >> p->name;

    cout << "Category           : ";
    cin >> p->category;

    cout << "Cooking Time       : ";
    while (!(cin >> p->cookingTime)) {
        clearCin();
        cout << "Cooking Time harus angka: ";
    }

    cout << "Servings           : ";
    while (!(cin >> p->servings)) {
        clearCin();
        cout << "Servings harus angka: ";
    }

    if (!insertRecipe(firstRecipe, p)) {
        delete p;
        cout << "Gagal menambah recipe!\n";
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        string nama;
        cout << "Ingredient #" << (i + 1) << " (atau 'done'): ";
        cin >> nama;
        if (nama == "done") break;

        adrIngredient q = createIngredient();
        q->name = nama;

        cout << "Quantity: ";
        while (!(cin >> q->quantity)) {
            clearCin();
            cout << "Quantity harus angka: ";
        }

        cout << "Unit: ";
        cin >> q->unit;

        insertIngredient(p, q);
    }
    cout << "Recipe berhasil ditambahkan!\n";
}

void deleteRecipe(adrRecipe &firstRecipe) {
    string id;
    cout << "Recipe ID yang dihapus: ";
    cin >> id;

    adrRecipe p = firstRecipe, prev = nullptr;
    while (p != nullptr && p->id != id) {
        prev = p;
        p = p->next;
    }
    if (p == nullptr) {
        cout << "Recipe tidak ditemukan!\n";
        return;
    }
    if (prev == nullptr) firstRecipe = p->next;
    else prev->next = p->next;

    deleteAllIngredients(p->firstIngredient);
    delete p;
    cout << "Recipe berhasil dihapus!\n";
}

void searchRecipe(adrRecipe firstRecipe) {
    string id;
    cout << "Recipe ID: ";
    cin >> id;

    adrRecipe p = findRecipe(firstRecipe, id);
    if (p == nullptr) {
        cout << "Recipe tidak ditemukan!\n";
        return;
    }
    cout << "\nID           : " << p->id
         << "\nName         : " << p->name
         << "\nCategory     : " << p->category
         << "\nCooking Time : " << p->cookingTime
         << "\nServings     : " << p->servings << endl;
}

void printAllRecipes(adrRecipe firstRecipe) {
    if (firstRecipe == nullptr) {
        cout << "Belum ada recipe!\n";
        return;
    }
    for (adrRecipe p = firstRecipe; p != nullptr; p = p->next) {
        cout << "\nID: " << p->id << " | " << p->name
             << " | " << p->category << " | " << p->cookingTime
             << " min | " << p->servings << " servings\n";
    }
}

adrIngredient createIngredient() {
    adrIngredient p = new ingredient;
    p->next = nullptr;
    return p;
}

bool insertIngredient(adrRecipe p, adrIngredient q) {
    if (p == nullptr || q == nullptr) return false;
    if (p->firstIngredient == nullptr) {
        p->firstIngredient = q;
    } else {
        adrIngredient r = p->firstIngredient;
        while (r->next != nullptr) r = r->next;
        r->next = q;
    }
    return true;
}

void addIngredient(adrRecipe firstRecipe) {
    string id;
    cout << "Recipe ID: ";
    cin >> id;
    adrRecipe p = findRecipe(firstRecipe, id);
    if (p == nullptr) {
        cout << "Recipe tidak ditemukan!\n";
        return;
    }

    adrIngredient q = createIngredient();
    cout << "Ingredient Name: ";
    cin >> q->name;

    cout << "Quantity: ";
    while (!(cin >> q->quantity)) {
        clearCin();
        cout << "Quantity harus angka: ";
    }

    cout << "Unit: ";
    cin >> q->unit;

    insertIngredient(p, q);
    cout << "Ingredient ditambahkan!\n";
}

adrIngredient findIngredient(adrRecipe p, string name) {
    if (p == nullptr) return nullptr;
    for (adrIngredient q = p->firstIngredient; q != nullptr; q = q->next) {
        if (q->name == name) return q;
    }
    return nullptr;
}

void editIngredient(adrRecipe firstRecipe) {
    string id, name;
    cout << "Recipe ID: ";
    cin >> id;
    adrRecipe p = findRecipe(firstRecipe, id);
    if (p == nullptr) {
        cout << "Recipe tidak ditemukan!\n";
        return;
    }

    cout << "Ingredient yang diedit: ";
    cin >> name;
    adrIngredient q = findIngredient(p, name);
    if (q == nullptr) {
        cout << "Ingredient tidak ditemukan!\n";
        return;
    }

    cout << "Nama baru: ";
    cin >> q->name;

    cout << "Quantity baru: ";
    while (!(cin >> q->quantity)) {
        clearCin();
        cout << "Quantity harus angka: ";
    }

    cout << "Unit baru: ";
    cin >> q->unit;

    cout << "Ingredient diedit!\n";
}

void deleteIngredient(adrRecipe firstRecipe) {
    string id, name;
    cout << "Recipe ID: ";
    cin >> id;
    adrRecipe p = findRecipe(firstRecipe, id);
    if (p == nullptr) {
        cout << "Recipe tidak ditemukan!\n";
        return;
    }

    cout << "Ingredient yang dihapus: ";
    cin >> name;

    adrIngredient q = p->firstIngredient, prev = nullptr;
    while (q != nullptr && q->name != name) {
        prev = q;
        q = q->next;
    }
    if (q == nullptr) {
        cout << "Ingredient tidak ditemukan!\n";
        return;
    }
    if (prev == nullptr) p->firstIngredient = q->next;
    else prev->next = q->next;
    delete q;
    cout << "Ingredient dihapus!\n";
}

void searchIngredient(adrRecipe firstRecipe) {
    string id, name;
    cout << "Recipe ID: ";
    cin >> id;
    adrRecipe p = findRecipe(firstRecipe, id);
    if (p == nullptr) {
        cout << "Recipe tidak ditemukan!\n";
        return;
    }

    cout << "Ingredient yang dicari: ";
    cin >> name;
    adrIngredient q = findIngredient(p, name);
    if (q == nullptr) cout << "Ingredient tidak ditemukan!\n";
    else cout << q->name << " : " << q->quantity << " " << q->unit << endl;
}

void printAllIngredients(adrRecipe p) {
    if (p == nullptr) {
        cout << "Recipe tidak ditemukan!\n";
        return;
    }
    if (p->firstIngredient == nullptr) {
        cout << "Belum ada ingredient!\n";
        return;
    }
    int i = 1;
    for (adrIngredient q = p->firstIngredient; q != nullptr; q = q->next) {
        cout << i++ << ". " << q->name << " (" << q->quantity << " " << q->unit << ")\n";
    }
}

void printAll(adrRecipe firstRecipe) {
    if (firstRecipe == nullptr) {
        cout << "Belum ada data!\n";
        return;
    }
    for (adrRecipe p = firstRecipe; p != nullptr; p = p->next) {
        cout << "\n=== " << p->id << " - " << p->name << " ===\n";
        printAllIngredients(p);
    }
}

int countIngredients(adrRecipe firstRecipe, string id) {
    adrRecipe p = findRecipe(firstRecipe, id);
    if (p == nullptr) return -1;
    int count = 0;
    for (adrIngredient q = p->firstIngredient; q != nullptr; q = q->next) count++;
    return count;
}

void calculateServings(adrRecipe firstRecipe) {
    string id;
    int newServings;
    cout << "Recipe ID: ";
    cin >> id;
    adrRecipe p = findRecipe(firstRecipe, id);
    if (p == nullptr) {
        cout << "Recipe tidak ditemukan!\n";
        return;
    }

    cout << "Servings baru: ";
    cin >> newServings;
    if (p->servings <= 0 || newServings <= 0) {
        cout << "Servings harus > 0!\n";
        return;
    }

    double factor = (double)newServings / p->servings;
    cout << "Target " << newServings << " servings (awal " << p->servings << "):\n";
    for (adrIngredient q = p->firstIngredient; q != nullptr; q = q->next) {
        cout << q->name << " : " << (q->quantity * factor) << " " << q->unit << endl;
    }
}

void deleteAllIngredients(adrIngredient &firstIngredient) {
    while (firstIngredient != nullptr) {
        adrIngredient p = firstIngredient;
        firstIngredient = firstIngredient->next;
        delete p;
    }
}

void deleteAllRecipes(adrRecipe &firstRecipe) {
    while (firstRecipe != nullptr) {
        adrRecipe p = firstRecipe;
        firstRecipe = firstRecipe->next;
        deleteAllIngredients(p->firstIngredient);
        delete p;
    }
}
