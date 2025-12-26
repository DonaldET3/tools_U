// Opal file breaker
// for Unix-like systems
// version 5
// written September 2024

#include <cstdlib>
// EXIT_FAILURE
// EXIT_SUCCESS

#include <iostream>
using std::cout;
using std::cerr;
using std::cin;

#include <exception>
using std::exception;

#include <stdexcept>
using std::runtime_error;

#include <ios>
// failbit, badbit
using std::ios_base;

#include <string>
using std::string;

#include <sstream>
using std::ostringstream;

#include <fstream>
using std::ofstream;
using std::ifstream;

#include <cstdint>
using std::uint64_t;

#include <boost/program_options.hpp>
namespace po = boost::program_options;

// multiply size by unit
uint64_t magnitude(char unit, uint64_t size)
{
	uint64_t check = 0;
	string s_err = "output file size too large";

	switch(unit)
	{
		case 'k': case 'K': check = size * 1000;
			if((check / 1000) != size)
				throw runtime_error(s_err); break;
		case 'm': case 'M': check = size * 1000000L;
			if((check / 1000000L) != size)
				throw runtime_error(s_err); break;
		case 'g': case 'G': check = size * 1000000000L;
			if((check / 1000000000L) != size)
				throw runtime_error(s_err); break;
		case 't': case 'T': check = size * 1000000000000LL;
			if((check / 1000000000000LL) != size)
				throw runtime_error(s_err); break;
		case 'p': case 'P': check = size * 1000000000000000LL;
			if((check / 1000000000000000LL) != size)
				throw runtime_error(s_err); break;
		case '\0': break;
		default: throw runtime_error("unrecognized unit");
	}
	if(check) size = check;

	return size;
}

void break_f(uint64_t size, string& first, int digits, string& last)
{
	char byte;
	uint64_t number = 0;
	ostringstream filename(ostringstream::ate);
	ofstream file;

	if(!cin.get(byte)) return;

	filename.fill('0');
	file.exceptions(ofstream::failbit | ofstream::badbit);

	while(!cin.eof())
	{
		if(++number == 0) throw runtime_error("too many output files");

		filename.str(first);
		filename.width(digits);
		filename << number << last;

		file.open(filename.str(), ofstream::binary);

		for(uint64_t i = 0; i < size; i++)
		{
			file.put(byte);
			if(!cin.get(byte)) break;
		}

		file.close();
	}
}

void merge_f(string& first, int digits, string& last)
{
	char byte;
	uint64_t number = 0;
	ostringstream filename(ostringstream::ate);
	ifstream file;

	filename.fill('0');
	file.exceptions(ifstream::badbit);

	while(1)
	{
		if(++number == 0) throw runtime_error("too many input files");

		filename.str(first);
		filename.width(digits);
		filename << number << last;

		file.open(filename.str(), ifstream::binary);
		if(!file.is_open()) break;

		while(file.get(byte)) cout.put(byte);

		file.close();
	}
}

int main(int argc, char **argv)
{
	try
	{
		uint64_t size;
		int digits;
		string unit, first, last;
		bool mode;

		string message = "Opal file breaker\nversion 5\n\n"
		"The file to break or merge is sent through a standard input or output stream.\n\n"
		"options";

		po::options_description desc(message);
		desc.add_options() // command line options
			("help,h", "print help and exit")
			("size,s", po::value<uint64_t>(&size)->default_value(0),
				"maximum size of broken output files")
			("unit,u", po::value<string>(&unit)->default_value(""),
				"unit scale (K, M, G, T, or P)")
			("first,a", po::value<string>(&first)->default_value(""),
				"first part of each file name")
			("digits,d", po::value<int>(&digits)->default_value(1),
				"minimum number of digits in the file number")
			("last,z", po::value<string>(&last)->default_value(""),
				"last part of each file name")
			("reconstruct,r", po::bool_switch(&mode), "reconstruction mode")
		;

		po::variables_map vm;
		po::store(po::parse_command_line(argc, argv, desc), vm);
		po::notify(vm); // put values in the variables

		if(vm.count("help"))
		{
			cerr << desc << '\n';
			return EXIT_SUCCESS;
		}

		if((!mode) and (size < 1))
			throw runtime_error("output file size must be greater than 0");
		if(digits < 1)
			throw runtime_error("number of digits must be greater than 0");

		size = magnitude(unit.front(), size);

		// enable stream exceptions
		cin.exceptions(ios_base::badbit);
		cout.exceptions(ios_base::failbit | ios_base::badbit);

		if(mode) merge_f(first, digits, last);
		else break_f(size, first, digits, last);
	}
	catch(exception& e)
	{
		cerr <<  e.what() << '\n';
		return EXIT_FAILURE;
	}
	catch(...)
	{
		cerr << "exception of unknown type\n";
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}

