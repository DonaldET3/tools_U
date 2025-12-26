// Opal hexadecimal converter
// for Unix-like systems
// version 4
// written September 2024

#include <iostream>
using std::cout;
using std::cerr;
using std::cin;
using std::hex;
using std::uppercase;

#include <exception>
using std::exception;

#include <stdexcept>
using std::runtime_error;

#include <ios>
// failbit, badbit
using std::ios_base;

#include <cstdlib>
// EXIT_FAILURE
// EXIT_SUCCESS

#include <string>
using std::string;
using std::stoul;

#include <cctype>
using std::isxdigit;

#include <boost/program_options.hpp>
namespace po = boost::program_options;

// convert binary input to hexadecimal digit pairs
void bth(int w)
{
	char c;
	int i = 0;

	cout.fill('0');
	cout << hex << uppercase;

	while(cin.get(c))
	{
		// field width gets reset every time output is sent
		cout.width(2);
		cout << (0xFF & (int)c);

		// insert a space between each digit pair
		if(++i < w) cout << ' ';
		else
		{
			// put a newline after width is reached
			cout << '\n';
			i = 0;
		}
	}

	// put a newline at the end
	if(i) cout << '\n';
}

// convert hexadecimal input to binary output
void htb()
{
	char c, b;

	while(cin.get(c))
	{
		// only accept hexadecimal digits
		if(isxdigit(c))
		{
			// convert the first 4 bits to binary
			b = stoul(string(1, c), nullptr, 16);

			// maybe that's all we get
			if(!cin.get(c))
			{
				cout << b;
				return;
			}

			// get the next 4 bits if they exist
			if(isxdigit(c)) b = (b << 4) | stoul(string(1, c), nullptr, 16);

			cout << b;
		}
	}
}

int main(int argc, char **argv)
{
	try
	{
		bool mode;
		int w;

		// help message header
		string message = "Opal hexadecimal converter\nversion 4\n\n"
		"default operation: convert binary bytes to hexadecimal text\n"
		"This program reads from standard input and writes to standard output.\n\n"
		"options";

		po::options_description desc(message);
		desc.add_options() // command line options
			("help,h", "print help and exit")
			("x2b,x", po::bool_switch(&mode),
				"convert hexadecimal text to binary bytes")
			("width,w", po::value<int>(&w)->default_value(26),
				"hexadecimal digit pairs to write per line (default: 26)")
		;

		po::variables_map vm;
		po::store(po::parse_command_line(argc, argv, desc), vm);
		po::notify(vm); // put values in the variables

		if(vm.count("help"))
		{
			cerr << desc << '\n';
			return EXIT_SUCCESS;
		}

		if(w < 1) throw runtime_error("width must be greater than zero");

		// enable stream exceptions
		cin.exceptions(ios_base::badbit);
		cout.exceptions(ios_base::failbit | ios_base::badbit);

		// process the data
		if(mode) htb();
		else bth(w);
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

