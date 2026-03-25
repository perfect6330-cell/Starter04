#include <iostream>
#include <vector>
#include <string>

class Ingredient
{
private:
    std::string name;
    int quantity;

public:
    Ingredient(const std::string& name, int quantity)
        : name(name), quantity(quantity) {
    }

    std::string getName() const
    {
        return name;
    }

    int getQuantity() const
    {
        return quantity;
    }
};

class PotionRecipe
{
private:
    std::string potionName;
    std::vector<Ingredient> ingredients;

public:
    PotionRecipe(const std::string& name, const std::vector<Ingredient>& ingredients)
        : potionName(name), ingredients(ingredients) {
    }

    std::string getPotionName() const
    {
        return potionName;
    }

    const std::vector<Ingredient>& getIngredients() const
    {
        return ingredients;
    }

    bool hasIngredient(const std::string& ingredientName) const
    {
        for (size_t i = 0; i < ingredients.size(); ++i)
        {
            if (ingredients[i].getName() == ingredientName)
            {
                return true;
            }
        }
        return false;
    }
};

class AlchemyWorkshop
{
private:
    std::vector<PotionRecipe> recipes;

public:
    void addRecipe(const PotionRecipe& recipe)
    {
        recipes.push_back(recipe);
    }

    const std::vector<PotionRecipe>& getRecipes() const
    {
        return recipes;
    }

    bool isEmpty() const
    {
        return recipes.empty();
    }

    std::vector<PotionRecipe> findByIngredient(const std::string& ingredientName) const
    {
        std::vector<PotionRecipe> result;

        for (size_t i = 0; i < recipes.size(); ++i)
        {
            if (recipes[i].hasIngredient(ingredientName))
            {
                result.push_back(recipes[i]);
            }
        }

        return result;
    }

    const PotionRecipe* findByName(const std::string& potionName) const
    {
        for (size_t i = 0; i < recipes.size(); ++i)
        {
            if (recipes[i].getPotionName() == potionName)
            {
                return &recipes[i];
            }
        }

        return nullptr;
    }

    bool removeByName(const std::string& potionName)
    {
        for (size_t i = 0; i < recipes.size(); ++i)
        {
            if (recipes[i].getPotionName() == potionName)
            {
                recipes.erase(recipes.begin() + i);
                return true;
            }
        }

        return false;
    }
};

class Printer
{
public:
    static void printOne(const PotionRecipe& recipe)
    {
        std::cout << "- 물약 이름: " << recipe.getPotionName() << "\n";
        std::cout << "  > 필요 재료: ";

        const std::vector<Ingredient>& ingredients = recipe.getIngredients();

        for (size_t i = 0; i < ingredients.size(); ++i)
        {
            std::cout << ingredients[i].getName()
                << " x" << ingredients[i].getQuantity();

            if (i < ingredients.size() - 1)
            {
                std::cout << ", ";
            }
        }

        std::cout << "\n";
    }

    static void printList(const std::vector<PotionRecipe>& list)
    {
        if (list.empty())
        {
            std::cout << "출력할 레시피가 없습니다.\n";
            return;
        }

        std::cout << "\n--- [ 레시피 목록 ] ---\n";
        for (size_t i = 0; i < list.size(); ++i)
        {
            printOne(list[i]);
        }
        std::cout << "----------------------\n";
    }
};

int main()
{
    AlchemyWorkshop shop;

    while (true)
    {
        std::cout << "\n========== 연금술 공방 관리 시스템 ==========\n";
        std::cout << "1. 레시피 제작\n";
        std::cout << "2. 전체 레시피 목록\n";
        std::cout << "3. 레시피 검색\n";
        std::cout << "4. 레시피 삭제\n";
        std::cout << "5. 종료\n";
        std::cout << "선택: ";

        int choice;
        std::cin >> choice;

        if (std::cin.fail())
        {
            std::cout << "잘못된 입력입니다. 숫자를 입력해주세요.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        std::cin.ignore(10000, '\n');

        if (choice == 1)
        {
            std::string name;
            std::cout << "물약 이름: ";
            std::getline(std::cin, name);

            if (name.empty())
            {
                std::cout << "물약 이름이 비어 있습니다.\n";
                continue;
            }

            std::vector<Ingredient> ingredients;

            while (true)
            {
                std::string ingredientName;
                std::cout << "재료 이름 (끝 입력 시 종료): ";
                std::getline(std::cin, ingredientName);

                if (ingredientName == "끝")
                {
                    break;
                }

                if (ingredientName.empty())
                {
                    std::cout << "재료 이름이 비어 있습니다. 다시 입력해주세요.\n";
                    continue;
                }

                int quantity;
                std::cout << "개수: ";
                std::cin >> quantity;

                if (std::cin.fail() || quantity <= 0)
                {
                    std::cout << "개수는 1 이상의 숫자로 입력해주세요.\n";
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    continue;
                }

                std::cin.ignore(10000, '\n');
                ingredients.push_back(Ingredient(ingredientName, quantity));
            }

            if (ingredients.empty())
            {
                std::cout << "재료가 없어 레시피 추가를 취소합니다.\n";
                continue;
            }

            shop.addRecipe(PotionRecipe(name, ingredients));
            std::cout << "레시피가 추가되었습니다.\n";
        }
        else if (choice == 2)
        {
            Printer::printList(shop.getRecipes());
        }
        else if (choice == 3)
        {
            if (shop.isEmpty())
            {
                std::cout << "레시피가 없습니다.\n";
                continue;
            }

            std::cout << "\n--- 검색 방식 선택 ---\n";
            std::cout << "1. 물약 이름 검색\n";
            std::cout << "2. 재료 검색\n";
            std::cout << "선택: ";

            int subChoice;
            std::cin >> subChoice;

            if (std::cin.fail())
            {
                std::cout << "잘못된 입력입니다.\n";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                continue;
            }

            std::cin.ignore(10000, '\n');

            if (subChoice == 1)
            {
                std::string potionName;
                std::cout << "물약 이름 입력: ";
                std::getline(std::cin, potionName);

                const PotionRecipe* found = shop.findByName(potionName);

                if (found == nullptr)
                {
                    std::cout << "해당 이름의 레시피를 찾지 못했습니다.\n";
                }
                else
                {
                    std::cout << "\n--- [ 검색 결과 ] ---\n";
                    Printer::printOne(*found);
                    std::cout << "---------------------\n";
                }
            }
            else if (subChoice == 2)
            {
                std::string ingredientName;
                std::cout << "재료 이름 입력: ";
                std::getline(std::cin, ingredientName);

                std::vector<PotionRecipe> result = shop.findByIngredient(ingredientName);
                Printer::printList(result);
            }
            else
            {
                std::cout << "잘못된 검색 메뉴 선택입니다.\n";
            }
        }
        else if (choice == 4)
        {
            if (shop.isEmpty())
            {
                std::cout << "삭제할 레시피가 없습니다.\n";
                continue;
            }

            std::string potionName;
            std::cout << "삭제할 물약 이름 입력: ";
            std::getline(std::cin, potionName);

            if (potionName.empty())
            {
                std::cout << "물약 이름이 비어 있습니다.\n";
                continue;
            }

            bool removed = shop.removeByName(potionName);

            if (removed)
            {
                std::cout << "'" << potionName << "' 레시피를 삭제했습니다.\n";
            }
            else
            {
                std::cout << "'" << potionName << "' 레시피를 찾지 못했습니다.\n";
            }
        }
        else if (choice == 5)
        {
            std::cout << "공방 문을 닫습니다...\n";
            break;
        }
        else
        {
            std::cout << "잘못된 선택입니다. 다시 시도하세요.\n";
        }
    }

    return 0;
}