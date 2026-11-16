#pragma once
namespace PatternScanner
{
	constexpr SIZE_T BUFFER_SIZE = 1000000; // 1MB buffer
	
	struct Signature
	{
		std::vector<uint8_t> bytes;
		std::string mask;
	};

	uintptr_t In_Scan(const uint8_t* pattern, const char* mask, uintptr_t begin, size_t size);

	uintptr_t Ex_Scan(const HANDLE& handle, const uint8_t* pattern, const char* mask, const uintptr_t& begin, const uintptr_t& end, const SIZE_T& bufferSize = BUFFER_SIZE);

	uint64_t get_offset_from_instruction(uintptr_t instruction_address, uintptr_t base_of_module);

	uint64_t get_offset_from_instruction_2(uintptr_t instruction_address, uintptr_t base_of_module);

	uint64_t get_offset_from_sig(uint8_t* signature, char* mask, uintptr_t start, uintptr_t end);

	uint64_t get_offset_from_sig_2(uint8_t* signature, char* mask, uintptr_t start, uintptr_t end);

	uint64_t get_offset_wrapper(const Signature& sig, uint64_t start, uint64_t end);

	uint64_t get_offset_wrapper_2(const Signature& sig, uint64_t start, uint64_t end);

	uintptr_t scan_range(const HANDLE& handle, const uint8_t* pattern, const char* mask, const uintptr_t begin, const uintptr_t end, const size_t bufferSize = BUFFER_SIZE);
};

