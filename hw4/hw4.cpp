
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

// PotionRecipe 클래스: 재료 목록을 vector<string>으로 변경
class PotionRecipe {
public:
    std::string potionName;
    std::vector<std::string> ingredients; // 단일 재료에서 재료 '목록'으로 변경

    // 생성자: 재료 목록을 받아 초기화하도록 수정
    PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
        : potionName(name), ingredients(ingredients) {
    }
};

class RecipeManager
{
private:
    std::vector<PotionRecipe> recipes;

public:
    // addRecipe 메서드: 재료 목록(vector)을 매개변수로 받도록 수정
    void addRecipe(const std::string& name, const std::vector<std::string>& ingredients) {
        recipes.push_back(PotionRecipe(name, ingredients));
    }

    PotionRecipe searchRecipeByName(std::string name)
    {
        auto it = find_if(recipes.begin(), recipes.end(), [name](const PotionRecipe& recipe) { return recipe.potionName == name; });
        if (it == recipes.end())
        {
            throw std::runtime_error("no recipe");
        }
        return *it;
    }

    std::vector<PotionRecipe> searchRecipeByIngredient(std::string ingredient)
    {
        std::vector<PotionRecipe> result;
        std::copy_if(recipes.begin(), recipes.end(), std::back_inserter(result),
            [ingredient](const PotionRecipe& recipe)
            {
                auto it = std::find(recipe.ingredients.begin(), recipe.ingredients.end(), ingredient);
                return it != recipe.ingredients.end();
            });
        return result;
    }

    const std::vector<PotionRecipe>& getAllRecipes() const
    {
        return recipes;
    }
};

class StockManager
{
private:
    std::map<std::string, int> potionStock;
    
    const int MAX_STOCK = 3;

public:
    void initializeStock(std::string potionName)
    {
        potionStock[potionName] = MAX_STOCK;
    }

    bool dispensePotion(std::string potionName)
    {
        if (potionStock[potionName] > 0)
        {
            potionStock[potionName]--;
            return true;
        }
        return false;
    }

    void returnPotion(std::string potionName)
    {
        potionStock[potionName] = std::min(potionStock[potionName] + 1, MAX_STOCK);
    }

    int getStock(std::string potionName)
    {
        return potionStock[potionName];
    }
};

// AlchemyWorkshop 클래스: 레시피 목록을 관리
class AlchemyWorkshop
{
private:
    RecipeManager recipeManager;
    StockManager stockManager;

public:
    void addRecipe(const std::string& name, const std::vector<std::string>& ingredients)
    {
        recipeManager.addRecipe(name, ingredients);
        stockManager.initializeStock(name);
        std::cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다." << std::endl;
    }

    // 모든 레시피 출력 메서드
    void displayAllRecipes() const
    {
        const auto& recipes = recipeManager.getAllRecipes();
        if (recipes.empty())
        {
            std::cout << "아직 등록된 레시피가 없습니다." << std::endl;
            return;
        }

        std::cout << "\n--- [ 전체 레시피 목록 ] ---" << std::endl;
        for (size_t i = 0; i < recipes.size(); ++i)
        {
            std::cout << "- 물약 이름: " << recipes[i].potionName << std::endl;
            std::cout << "  > 필요 재료: ";

            // 재료 목록을 순회하며 출력
            for (size_t j = 0; j < recipes[i].ingredients.size(); ++j)
            {
                std::cout << recipes[i].ingredients[j];
                // 마지막 재료가 아니면 쉼표로 구분
                if (j < recipes[i].ingredients.size() - 1)
                {
                    std::cout << ", ";
                }
            }
            std::cout << std::endl;
        }
        std::cout << "---------------------------\n";
    }

    PotionRecipe searchRecipeByName(std::string name)
    {
        return recipeManager.searchRecipeByName(name);
    }

    std::vector<PotionRecipe> searchRecipeByIngredient(std::string name)
    {
        return recipeManager.searchRecipeByIngredient(name);
    }

    int getStock(std::string name)
    {
        return stockManager.getStock(name);
    }

    bool dispensePotion(std::string name)
    {
        return stockManager.dispensePotion(name);
    }

    void returnPotion(std::string name)
    {
        stockManager.returnPotion(name);
    }
};

/// <summary>
/// output 출력 후, string 값 입력
/// ex) inputString("입력하라: ")  >>>  console 창 [ 입력하라: (string input value) ]
/// </summary>
/// <param name="output"></param>
/// <returns></returns>
std::string inputString(std::string output)
{
    std::string name;
    std::cout << output;
    std::cin.ignore(10000, '\n');
    std::getline(std::cin, name);
    return name;
}

int main() {
    AlchemyWorkshop myWorkshop;

    bool bOpen = true;
    while (bOpen) {
        std::cout << "⚗️ 연금술 공방 관리 시스템" << std::endl;
        std::cout << "1. 레시피 추가" << std::endl;
        std::cout << "2. 모든 레시피 출력" << std::endl;
        std::cout << "3. 레시피 이름으로 검색" << std::endl;
        std::cout << "4. 레시피 재료로 검색" << std::endl;
        std::cout << "5. 물약 재고 확인" << std::endl;
        std::cout << "6. 물약 지급 - 이름 검색" << std::endl;
        std::cout << "7. 물약 지급 - 재료 검색" << std::endl;
        std::cout << "8. 물약 공병 반환" << std::endl;
        std::cout << "9. 종료" << std::endl;
        std::cout << "선택: ";

        int choice;
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cout << "잘못된 입력입니다. 숫자를 입력해주세요." << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

		switch (choice)
		{
			case 1:
			{
                std::string name = inputString("물약 이름: ");

				// 여러 재료를 입력받기 위한 로직
				std::vector<std::string> ingredients_input;
				std::string ingredient;
				std::cout << "필요한 재료들을 입력하세요. (입력 완료 시 '끝' 입력)" << std::endl;

				while (true) {
					std::cout << "재료 입력: ";
					std::getline(std::cin, ingredient);

					// 사용자가 '끝'을 입력하면 재료 입력 종료
					if (ingredient == "끝") {
						break;
					}
					ingredients_input.push_back(ingredient);
				}

				// 입력받은 재료가 하나 이상 있을 때만 레시피 추가
				if (!ingredients_input.empty()) {
					myWorkshop.addRecipe(name, ingredients_input);
				}
				else
                {
					std::cout << ">> 재료가 입력되지 않아 레시피 추가를 취소합니다." << std::endl;
				}

				break;
			}
			case 2:
			{
				myWorkshop.displayAllRecipes();
                break;
			}
            case 3:
            {
                std::string potionName = inputString("물약 이름: ");
                try
                {
                    const PotionRecipe& recipe = myWorkshop.searchRecipeByName(potionName);
                    std::cout << "- " << potionName << "의 재료는 다음과 같습니다" << std::endl;
                    std::cout << "  > " << recipe.ingredients[0];
                    for (int i = 1; i < recipe.ingredients.size(); i++)
                    {
                        std::cout << " / " << recipe.ingredients[i];
                    }
                    std::cout << std::endl;
                }
                catch (std::exception& e)
                {
                    std::cout << "- " << "이름이 " << potionName << "인 레시피가 없습니다." << std::endl;
                }
                std::cout << "---------------------------\n";
                break;
            }
            case 4:
            {
                std::string ingredient = inputString("물약 이름: ");
                const std::vector<PotionRecipe>& recipes = myWorkshop.searchRecipeByIngredient(ingredient);
                if (recipes.empty())
                {
                    std::cout << "- " << ingredient << "을 사용하는 레시피가 없습니다" << std::endl;
                }
                else
                {
                    std::cout << "- " << ingredient << "을 사용하는 레시피는 다음과 같습니다." << std::endl;
                    std::cout << "  > " << recipes[0].potionName;
                    for (int i = 1; i < recipes.size(); i++)
                    {
                        std::cout << " / " << recipes[i].potionName;
                    }
                    std::cout << std::endl;
                }
                std::cout << "---------------------------\n";
                break;
            }
			case 5:
			{
                std::string potionName = inputString("물약 이름: ");
                int stock = myWorkshop.getStock(potionName);
                std::cout << "- " << potionName << "의 남은 수량은 " << stock << "개입니다." << std::endl;
                std::cout << "---------------------------\n";
                break;
			}
            case 6:
            {
                std::string potionName = inputString("물약 이름: ");
                bool dispense = myWorkshop.dispensePotion(potionName);
                std::cout << std::endl;
                if (dispense)
                {
                    std::cout << "- " << potionName << " 1개 지급 완료" << std::endl;
                    std::cout << "  > 남은 수량: " << myWorkshop.getStock(potionName) << "개" << std::endl;
                }
                else
                {
                    std::cout << "- " << potionName << "은 남은 물량이 없습니다" << std::endl;
                }
                std::cout << "---------------------------\n";
                break;
            }
            case 7:
            {
                std::string ingredient = inputString("재료 이름: ");
                const std::vector<PotionRecipe>& recipes = myWorkshop.searchRecipeByIngredient(ingredient);
                for (int i = 0; i < recipes.size(); i++)
                {
                    std::string potionName = recipes[i].potionName;
                    bool dispense = myWorkshop.dispensePotion(potionName);
                    std::cout << std::endl;
                    if (dispense)
                    {
                        std::cout << "- " << potionName << " 1개 지급 완료" << std::endl;
                        std::cout << "  > 남은 수량: " << myWorkshop.getStock(potionName) << "개" << std::endl;
                    }
                    else
                    {
                        std::cout << "- " << potionName << "은 남은 물량이 없습니다" << std::endl;
                    }
                }
                std::cout << "---------------------------\n";
                break;
            }
            case 8:
            {
                std::string potionName = inputString("물약 이름: ");
                myWorkshop.returnPotion(potionName);
                std::cout << "- " << potionName << "을 반환하였습니다." << std::endl;
                std::cout << "---------------------------\n";
                break;
            }
			case 9:
			{
                bOpen = false;
				std::cout << "공방 문을 닫습니다..." << std::endl;
				break;

			}
			default:
			{
				std::cout << "잘못된 선택입니다. 다시 시도하세요." << std::endl;
                break;
			}
		}
    }

    return 0;
}