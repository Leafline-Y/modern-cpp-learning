#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>

int main()
{
    std::vector<int> tokens = {
        128, 256, 512, 1024, 2048
    };

    // Step 1：remove_if

    tokens.erase(std::remove_if(tokens.begin(), tokens.end(), [](int token) {
		return token < 256;
		}), tokens.end());
    //Step 2：transform 

	std::transform(tokens.begin(), tokens.end(), tokens.begin(), [](int token) {
		return token * 2;
		});

    //Step 3：for_each
	int total_tokens = 0;

	std::for_each(tokens.begin(), tokens.end(), [&total_tokens](int token) {
		std::cout << token <<" " ;
		total_tokens += token;
		});

    std::cout << std::endl << "Total tokens: " << total_tokens << std::endl;

    return 0;
}