#include <iostream>
#include <fstream>
#include <exception>
#include <string>
#include <algorithm> // swap

class Address {
public:
	Address(std::string city, std::string street, int home, int apart) :
		city(city),
		street(street),
		home(home),
		apart(apart)
	{}

	std::string getFormatAddress() const {
		std::string finalStr{ "" };
		finalStr = city + ", " + street + ", " + std::to_string(home) + ", " + std::to_string(apart);
		return finalStr;
	}
	std::string getCity() const {
		return city;
	}
private:
	std::string city{ "" };
	std::string street{ "" };
	int home{ 0 };
	int apart{ 0 };
};
void sort(Address* addresses[], int size) {	//использовал сортировку вставками

	for (int i = 1; i < size; i++) {
		int j = i - 1;
		while (j >= 0 && (addresses[j]->getCity() > addresses[j + 1]->getCity())) {
			std::swap(addresses[j], addresses[j + 1]);
			j--;
		}
	}
}

void readAndWrite() {
	int amountOfAddresses{ 0 };

	std::ifstream fileIn("in.txt");
	if (!fileIn.is_open()) throw std::runtime_error("Не удалось открыть файл для чтения.\n");
	fileIn >> amountOfAddresses;
	Address** allAddr = new Address*[amountOfAddresses];

	for (int i = 0; i < amountOfAddresses; ++i) {
		std::string city{""}, street{ "" };
		int home{ 0 }, apart{ 0 };
		fileIn >> city >> street >> home >> apart;
		allAddr[i] = new Address(city, street, home, apart);
	}

	sort(allAddr, amountOfAddresses);

	std::ofstream fileOut("out.txt");
	if (!fileOut.is_open()) throw std::runtime_error("Не удалось открыть файл для записи.\n");
	fileOut << amountOfAddresses << "\n";
	for (int i = 0; i < amountOfAddresses; ++i) {
		fileOut << allAddr[i]->getFormatAddress() << "\n";
	}
	
	for (int i = 0; i < amountOfAddresses; ++i) {
		delete allAddr[i];
	}
	delete[] allAddr;
}

int main() {
	setlocale(LC_ALL, "RUSSIAN");
	try {
		readAndWrite();
	}
	catch (const std::exception& ex) {
		std::cerr << "Error: " << ex.what() << std::endl;
		return 1;
	}
	return EXIT_SUCCESS;
}
