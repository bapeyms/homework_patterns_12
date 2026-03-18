#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Observer
{
public:
	virtual void update() = 0;
	virtual ~Observer() = default;
};

class Subject
{
	vector<Observer*> observers;
public:
	void attach(Observer* ob)
	{
		observers.push_back(ob);
	}
	void detach(Observer* ob)
	{
		auto iter = find(observers.begin(), observers.end(), ob);
		if (iter != observers.end())
		{
			observers.erase(iter);
		}
	}
	void notify()
	{
		for (Observer* ob : observers)
		{
			ob->update();
		}
	}
};
class TemperatureSensor : public Subject
{
	double temperature;
	bool alert;
public:
	double getTemperature()
	{
		return temperature;
	}
	void setTemperature(double t)
	{
		temperature = t;
		notify();
	}
	bool getAlert()
	{
		return alert;
	}
	void setAlert(bool a)
	{
		alert = a;
	}
};

class TemperatureObserver : public Observer
{
protected:
	TemperatureSensor* temperatureSensor;
	string name;
public:
	TemperatureObserver(TemperatureSensor* temperatureSensor, string name)
	{
		this->temperatureSensor = temperatureSensor;
		this->name = name;
	}
	TemperatureSensor* getTemperatureSensor()
	{
		return this->temperatureSensor;
	}
	void setTemperatureSensor(TemperatureSensor* temperatureSensor)
	{
		this->temperatureSensor = temperatureSensor;
	}
};
class ConsoleDisplayObserver : public TemperatureObserver
{
public:
	ConsoleDisplayObserver(TemperatureSensor* temperatureSensor, string name) 
		:TemperatureObserver(temperatureSensor, name) {}
	void update() override 
	{
		cout << "[" << name << "] Current temperature: " << temperatureSensor->getTemperature() << "C" << endl;
	}
};
class LoggerObserver : public TemperatureObserver 
{
public:
	LoggerObserver(TemperatureSensor* temperatureSensor, string name)
		:TemperatureObserver(temperatureSensor, name) {}
	void update() override 
	{
		cout << "[LOG] Entry to the log: Temperature changed by " << temperatureSensor->getTemperature() << "C" << endl;
	}
};
class AlarmSystemObserver : public TemperatureObserver
{
public:
	AlarmSystemObserver(TemperatureSensor* temperatureSensor, string name)
		:TemperatureObserver(temperatureSensor, name) {}
	void update() override 
	{
		if (temperatureSensor->getTemperature() >= 30.0) 
		{
			cout << "[!!! ALARM !!!] " << name << ": Warning! The 30C threshold has been exceeded!" << endl;
		}
	}
};

int main()
{
	TemperatureSensor* sensor = new TemperatureSensor();
	
	Observer* ob1 = new ConsoleDisplayObserver(sensor, "Console Display Observer");
	Observer* ob2 = new LoggerObserver(sensor, "Logger Observer");
	Observer* ob3 = new AlarmSystemObserver(sensor, "Alarm System Observer");
	
	sensor->attach(ob1);
	sensor->attach(ob2);
	sensor->attach(ob3);

	cout << "- Temperature = 29 -" << endl;
	sensor->setTemperature(29);
	cout << endl;

	cout << "- Temperature = 39 -" << endl;
	sensor->setTemperature(39);
	cout << endl;

	delete ob1;
	delete ob2;
	delete ob3;
	return 0;
}