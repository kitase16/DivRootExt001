#include <iostream>
#include <cmath>
#include <cstdint>

//fuse number compresser and decompressor. by K4rian
//uses divmodroot method to compress big integers into smaller components.
//needs to alithmetically reconstruct the original number from its components.
//any way fuse array needed for multiple fuse numbers.
//this toy use for imagine big integer compression. so image saver.

template<class BI, class Ro >
struct DivRoot {
	BI Num;
	Ro Root;
	BI Mod;
};

typedef std::uint64_t BigInt; // Placeholder for a big integer type

template<class BI>
DivRoot<BI, double> DivModRoot_Enc(const BI& Number) {
	DivRoot<BI, double> result;
	double R = 0;
	std::size_t i = 0;
	for (i = 1; i < 1024; i++) {
		R = std::pow(static_cast<double>(Number), 1.0 / static_cast<double>(i));
		if (R < 256.0) {
			break;
		}
	}
	result.Root = static_cast<double>(i - 1);
	result.Num = static_cast<BI>(std::pow(static_cast<double>(Number), 1.0 / result.Root+1));;
	result.Mod = Number % static_cast<BI>(std::pow(R, std::sqrt(static_cast<double>(result.Num))));
	return result;
}
template<class BI>
BigInt DivModRoot_Dec(const DivRoot<BI, double>& Encoded) {
	BigInt R = static_cast<BigInt>(std::pow(static_cast<double>(Encoded.Num), Encoded.Root));
	R += Encoded.Mod;
	return R;
}

int main() {
	BigInt originalNumber = 12345678901234567890ULL; // Example big integer
	DivRoot<BigInt, double> encoded = DivModRoot_Enc(originalNumber);
	BigInt decodedNumber = DivModRoot_Dec(encoded);
	std::cout << "Original Number: " << originalNumber << std::endl;
	std::cout << "Encoded Num: " << encoded.Num << ", Root: " << encoded.Root << ", Mod: " << encoded.Mod << std::endl;
	std::cout << "Decoded Number: " << decodedNumber << std::endl;
	if (originalNumber == decodedNumber) {
		std::cout << "Success: Decoded number matches the original number." << std::endl;
	} else {
		std::cout << "Error: Decoded number does not match the original number." << std::endl;
	}
	return 0;
}