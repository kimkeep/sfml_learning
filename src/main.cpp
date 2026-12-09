#include <iostream>
#include <stdexcept>
#include <string>

class Tracer {

private:
	std::string name_;

public:
	explicit Tracer(const std::string& name)
		: name_(name)
	{
		std::cout<<"Constructor: "<<name_<<"\n";
	}
	~Tracer()
	{; 
		std::cout<<"Destructor: "<<name_<<"\n";
	}
};

struct Pair
{
	Tracer first{"First"};
	Tracer second{"Second"};
};

void scopeDemo() {
	Tracer a("a");
	{
		Tracer b("b");
		Tracer c("c");
	}
	Tracer d("d");
}

void mayThrow() {
	Tracer t("inside mayThrow");
	throw std::runtime_error("boom");
	std::cout<<"never print\n";
}

int main() {
	std::cout<<"1.scope\n";
	scopeDemo();

	std::cout<<"2.exception\n";
	try{
		Tracer outer("outer");
		mayThrow();
	}
	catch(const std::exception& e) {
		std::cout<<"caught: "<<e.what()<<"\n";
	}

	std::cout<<"3.member\n";
	{
		Pair pair;
	}
	std::cout<<"4.heap\n";
	Tracer* leaked = new Tracer("Heap");
	(void) leaked;

	std::cout<<"end of main\n";
}