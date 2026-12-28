#ifndef RESEP_H
#define RESEP_H

#include <iostream>
#include <string>
using namespace std;

typedef struct recipe* adrRecipe;
typedef struct ingredient* adrIngredient;

struct ingredient {
    string name;
    double quantity;
    string unit;
    adrIngredient next;
};

struct recipe {
    string id;
    string name;
    string category;
    int cookingTime;
    int servings;
    adrIngredient firstIngredient;
    adrRecipe next;
};

adrRecipe createRecipe();
bool insertRecipe(adrRecipe &firstRecipe, adrRecipe p);
void addRecipe(adrRecipe &firstRecipe);
void deleteRecipe(adrRecipe &firstRecipe);
adrRecipe findRecipe(adrRecipe firstRecipe, string id);
void searchRecipe(adrRecipe firstRecipe);
void printAllRecipes(adrRecipe firstRecipe);

adrIngredient createIngredient();
bool insertIngredient(adrRecipe p, adrIngredient q);
void addIngredient(adrRecipe firstRecipe);
void editIngredient(adrRecipe firstRecipe);
void deleteIngredient(adrRecipe firstRecipe);
adrIngredient findIngredient(adrRecipe p, string ingredientName);
void searchIngredient(adrRecipe firstRecipe);
void printAllIngredients(adrRecipe firstRecipe);

void printAll(adrRecipe firstRecipe);
int countIngredients(adrRecipe firstRecipe, string id);
void calculateServings(adrRecipe firstRecipe);
void deleteAllIngredients(adrIngredient &firstIngredient);
void deleteAllRecipes(adrRecipe &firstRecipe);

#endif
