#include <iostream>
#include <limits>
#include "resep.h"
using namespace std;

int main() {
    adrRecipe firstRecipe = nullptr;
    int choice;

    do {
        cout << "\n1. Add Recipe\n2. Delete Recipe\n3. Search Recipe\n4. Print All Recipes\n"
             << "5. Add Ingredient\n6. Edit Ingredient\n7. Delete Ingredient\n8. Search Ingredient\n"
             << "9. Print All Ingredients\n10. Count Ingredients\n11. Calculate Servings\n12. Print All Data\n0. Exit\nChoose: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        string id;
        switch (choice) {
            case 1: addRecipe(firstRecipe); break;
            case 2: deleteRecipe(firstRecipe); break;
            case 3: searchRecipe(firstRecipe); break;
            case 4: printAllRecipes(firstRecipe); break;
            case 5: addIngredient(firstRecipe); break;
            case 6: editIngredient(firstRecipe); break;
            case 7: deleteIngredient(firstRecipe); break;
            case 8: searchIngredient(firstRecipe); break;
            case 9:
                cout << "Recipe ID: "; cin >> id;
                printAllIngredients(findRecipe(firstRecipe, id));
                break;
            case 10: {
                cout << "Recipe ID: "; cin >> id;
                int total = countIngredients(firstRecipe, id);
                if (total == -1) cout << "Recipe tidak ditemukan!\n";
                else cout << "Total: " << total << endl;
                break;
            }
            case 11: calculateServings(firstRecipe); break;
            case 12: printAll(firstRecipe); break;
            case 0: deleteAllRecipes(firstRecipe); cout << "Selesai!\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (choice != 0);

    return 0;
}
