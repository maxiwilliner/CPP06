#include "Serializer.hpp"
#include <iostream>

int main() {
    std::cout << "============================================" << std::endl;
    std::cout << "         TEST 1: Stack Data Object          " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        Data originalData;
        originalData.name = "Arthur Dent";
        originalData.age = 42;
        originalData.score = 99.5;

        std::cout << "Original Data address: " << &originalData << std::endl;
        std::cout << "Original Data contents: { name: \"" << originalData.name
                  << "\", age: " << originalData.age
                  << ", score: " << originalData.score << " }" << std::endl;

        uintptr_t serialized = Serializer::serialize(&originalData);
        std::cout << "Serialized raw integer (hex): 0x" << std::hex << serialized << std::dec << std::endl;
        std::cout << "Serialized raw integer (dec): " << serialized << std::endl;

        Data* deserialized = Serializer::deserialize(serialized);
        std::cout << "Deserialized Data pointer: " << deserialized << std::endl;
        std::cout << "Deserialized Data contents: { name: \"" << deserialized->name
                  << "\", age: " << deserialized->age
                  << ", score: " << deserialized->score << " }" << std::endl;

        if (deserialized == &originalData) {
            std::cout << "SUCCESS: Deserialized pointer equals original pointer!" << std::endl;
        } else {
            std::cout << "ERROR: Pointers do not match!" << std::endl;
        }
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "         TEST 2: Heap Data Object           " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        Data* heapData = new Data;
        heapData->name = "Ford Prefect";
        heapData->age = 200;
        heapData->score = 42.42;

        std::cout << "Heap Data address: " << heapData << std::endl;
        std::cout << "Heap Data contents: { name: \"" << heapData->name
                  << "\", age: " << heapData->age
                  << ", score: " << heapData->score << " }" << std::endl;

        uintptr_t raw = Serializer::serialize(heapData);
        std::cout << "Serialized raw integer: 0x" << std::hex << raw << std::dec << std::endl;

        Data* recovered = Serializer::deserialize(raw);
        std::cout << "Recovered Data pointer: " << recovered << std::endl;
        std::cout << "Recovered Data contents: { name: \"" << recovered->name
                  << "\", age: " << recovered->age
                  << ", score: " << recovered->score << " }" << std::endl;

        if (recovered == heapData) {
            std::cout << "SUCCESS: Recovered pointer matches heap pointer!" << std::endl;
        } else {
            std::cout << "ERROR: Pointers do not match!" << std::endl;
        }

        delete heapData;
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "          TEST 3: NULL Pointer Test         " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        Data* nullPtr = NULL;
        uintptr_t rawNull = Serializer::serialize(nullPtr);
        Data* recoveredNull = Serializer::deserialize(rawNull);

        std::cout << "Original: " << nullPtr << ", Raw: " << rawNull << ", Recovered: " << recoveredNull << std::endl;
        if (recoveredNull == NULL) {
            std::cout << "SUCCESS: NULL pointer preserved through serialization!" << std::endl;
        } else {
            std::cout << "ERROR: NULL pointer serialization failed!" << std::endl;
        }
    }

    return 0;
}
