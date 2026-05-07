#include <iostream>

using namespace std;

// Factory Method

class Delivery
{
public:
    virtual void sendPackage() = 0;

    virtual ~Delivery() {}
};

class CarDelivery : public Delivery
{
public:
    CarDelivery()
    {
        cout << "Car delivery created\n";
    }

    void sendPackage() override
    {
        cout << "Package delivered by road\n\n";
    }
};

class BoatDelivery : public Delivery
{
public:
    BoatDelivery()
    {
        cout << "Boat delivery created\n";
    }

    void sendPackage() override
    {
        cout << "Package delivered by sea\n\n";
    }
};

class DeliveryFactory
{
public:
    virtual Delivery* createDelivery() = 0;

    virtual ~DeliveryFactory() {}
};

class RoadFactory : public DeliveryFactory
{
public:
    Delivery* createDelivery() override
    {
        return new CarDelivery();
    }
};

class SeaFactory : public DeliveryFactory
{
public:
    Delivery* createDelivery() override
    {
        return new BoatDelivery();
    }
};

Delivery* createOrder(DeliveryFactory* factory)
{
    return factory->createDelivery();
}

int main()
{
    DeliveryFactory* factory =
        new RoadFactory();

    Delivery* order =
        createOrder(factory);

    order->sendPackage();

    delete order;
    delete factory;

    factory = new SeaFactory();

    order = createOrder(factory);

    order->sendPackage();

    delete order;
    delete factory;

    return 0;
}