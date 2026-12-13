#include "pipe.h"
#include "Checks.h"
#include <stdexcept>
#include <string>
#include <cmath>
#include <limits>

namespace
{
    std::string readLine(std::istream& in)
    {
        std::string line;
        if (!std::getline(in, line))
            throw std::runtime_error("Unexpected end of file");
        return line;
    }

    int parseInt(const std::string& s, const char* field)
    {
        std::size_t pos = 0;
        int v = std::stoi(s, &pos);
        if (pos != s.size())
            throw std::runtime_error(std::string("Invalid value of ") + field);
        return v;
    }

    double parseDouble(const std::string& s, const char* field)
    {
        std::size_t pos = 0;
        double v = std::stod(s, &pos);
        if (pos != s.size())
            throw std::runtime_error(std::string("Invalid value of ") + field);
        return v;
    }
}

int Pipe::MaxID = 0;

Pipe::Pipe() : id(++MaxID) {}
Pipe::Pipe(int id_) : id(id_) {}

int Pipe::getId() const { return id; }

void Pipe::ToggleStatus() { working = !working; }

int Pipe::getMaxID() { return MaxID; }
void Pipe::setMaxID(int value) { MaxID = value; }

const std::string& Pipe::getName() const { return name; }
double Pipe::getLength() const { return length; }
int Pipe::getDiameter() const { return diameter; }
bool Pipe::isWorking() const { return working; }

int Pipe::getStartCS() const { return startCS; }
int Pipe::getEndCS() const { return endCS; }
bool Pipe::isConnected() const { return startCS != 0 && endCS != 0; }
void Pipe::connect(int from, int to) { startCS = from; endCS = to; }
void Pipe::disconnect() { startCS = 0; endCS = 0; }

int Pipe::getCapacity() const
{
    if (!working || length <= 0) return 0;

    constexpr double K = 10000.0;
    double d = diameter / 1000.0; 
    return static_cast<int>(std::lround(K * std::sqrt(std::pow(d, 5) / length)));
}
double Pipe::getWeight() const
{
    return working ? length : std::numeric_limits<double>::infinity();
}

void Pipe::inputWithDiameter(std::istream& in, int diam)
{
    std::cout << "\n";
    name = inputName(in, "Enter the pipeline Name: ");
    length = inputPositiveDouble(in, "Enter the pipeline length in km: ");
    diameter = diam;
    working = inputNumber<int>(in, "Select the pipeline status, where 1 - working, 0 - broken: ", 0, 1) == 1;
    std::cout << "\n";
}

std::ostream& operator<<(std::ostream& out, const Pipe& p)
{
    out << "The pipeline:" << std::endl;
    out << "Id:       " << p.id << std::endl;
    out << "Name:     " << p.name << std::endl;
    out << "Length:   " << p.length << " km" << std::endl;
    out << "Diameter: " << p.diameter << " mm" << std::endl;
    out << "Status:   " << (p.working ? "working" : "broken") << std::endl;
    if (p.isConnected())
        out << "Connected: CS " << p.startCS << " -> CS " << p.endCS << std::endl;
    else
        out << "Connected: no" << std::endl;
    out << std::endl;
    return out;
}

std::istream& operator>>(std::istream& in, Pipe& p)
{
    std::cout << "\n";
    p.name = inputName(in, "Enter the pipeline Name: ");
    p.length = inputPositiveDouble(in, "Enter the pipeline length in km: ");
    p.diameter = inputDiameter(in, "Enter the pipeline diameter (500, 700, 1000, 1400): ");
    p.working = inputNumber<int>(in, "Select the pipeline status, where 1 - working, 0 - broken: ", 0, 1) == 1;
    std::cout << "\n";
    return in;
}

std::ofstream& operator<<(std::ofstream& out, const Pipe& p)
{
    out << "P\n"
        << p.id << "\n"
        << p.name << "\n"
        << p.length << "\n"
        << p.diameter << "\n"
        << p.working << "\n"
        << p.startCS << "\n"
        << p.endCS << "\n";
    return out;
}

std::ifstream& operator>>(std::ifstream& in, Pipe& p)
{
    std::string name = readLine(in);
    if (name.empty())
        throw std::runtime_error("Empty pipe name");

    double length = parseDouble(readLine(in), "pipe length");
    if (length <= 0)
        throw std::runtime_error("Pipe length must be positive");

    int diameter = parseInt(readLine(in), "pipe diameter");
    if (diameter != 500 && diameter != 700 && diameter != 1000 && diameter != 1400)
        throw std::runtime_error("Invalid pipe diameter");

    int working = parseInt(readLine(in), "pipe status");
    if (working != 0 && working != 1)
        throw std::runtime_error("Invalid pipe status");

    int from = parseInt(readLine(in), "pipe entry CS");
    int to = parseInt(readLine(in), "pipe exit CS");
    if (from < 0 || to < 0)
        throw std::runtime_error("Negative CS id in pipe");
    if ((from == 0) != (to == 0))
        throw std::runtime_error("Pipe has only one end connected");
    if (from != 0 && from == to)
        throw std::runtime_error("Pipe entry and exit CS are the same");

    p.name = name;
    p.length = length;
    p.diameter = diameter;
    p.working = (working == 1);
    p.startCS = from;
    p.endCS = to;
    return in;
}
