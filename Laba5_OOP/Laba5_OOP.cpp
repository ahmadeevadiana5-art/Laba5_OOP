// Laba5_OOP.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include<string>
#include<memory>
#include<vector>


using namespace std;

//метод - функция объявленная внутри класса и имеющая доступ к полям этого класса

/* 1) методы объявляем только внутри класса
2) саму реализацию уже пишем после него
*/


class Animal
{
public: 

    string name;

    //обычный конструктор
    Animal(string NameAnimal) : name(NameAnimal)
    {
        cout << "Конструктор Животные: " << name << endl;
    }

    //конструктор из указателя
    Animal(Animal* obj) :name("Копия из указателя" + obj->name)
    {
        cout << "Конструктор Animal из указателя: " << name << endl;
    }

    //конструктор из ссылки
    Animal(Animal& obj) :name("Копия из ссылки" + obj.name)
    {
        cout << "Конструктор Animal из ссылки: " << name << endl;
    }

    //конструктор копирования
    Animal(const Animal& obj) :name("Копия " + obj.name)
    {
        cout << "Конструктор копирования Animal: " << name << endl;
    }



    //виртуальный деструктор 
    virtual ~Animal()
    {
        cout << "Деструктор Animal: " << name << endl;
    }

    //обычный метод - перекроется
    void speak()
    {
        cout << " " << name << "говорит " << endl;
    }

    //виртуальный метод - переопределится
    virtual void move()
    {
        cout << " " << name << "двигается " << endl;
    }


    //метод, который вызывает другие методы
    //метод 1 базового класса - introduce()
    void introduce()
    {
        cout << "Я - " << name << endl;
        speak(); //не виртуальный метод - метод2
        cout << " ";
        move(); //виртуальный метод - метод 2
    }

    //проверка типо для работы с указателем
    virtual string getType()
    {
        return "Animal";
    }

    virtual bool isA(string type)
    {
        return type == "Animal";
    }
};


class Dog : public Animal
{
public: 
    Dog(string NameDog) :Animal(NameDog)
    {
        cout << "Конструктор Dog: " << name << endl;

    }

    Dog(Dog* obj) :Animal(obj)
    {
        name = "Копия_Dog_из_указателя_" + obj->name;
        cout << "Конструктор Dog из указателя: " << name << endl;
    }

    Dog(Dog& obj) : Animal(obj)
    {
        name = "Копия_Dog_из_ссылки_" + obj.name;
        cout << "Конструктор Dog из ссылки: " << name << endl;
    }
    

    Dog(const Dog& obj) :Animal(obj)
    {
        name = "Копия Dog " + obj.name;
        cout << "Конструктор копирования Dog: " << name << endl;
    }
    //перекрываем метод speak - метод2(не виртуальный)
    void speak()
    {
        cout << " " << name << " говорит: Гав-Гав. " << endl;
    }

    //переопределяем виртуальный метод move  - метод2
    void move()override
    {
        cout << " " << name << "двигается: Бегает на четырех лапах." << endl;
    }

    //переопределяем витртуальный деструктор
    ~Dog() override
    {
        cout << "Деструктор Dog" << name << endl;

    }

    string getType() override
    {
        return "Dog";
    }

    bool isA(string type) override
    {
        return type == "Dog" || Animal::isA(type); //проверяем свой тип и потом тип у родителя
    }
};

class Bird : public Animal
{
public:
    Bird(string NameBird) :Animal(NameBird)
    {
        cout << "Птицы: " << name << endl;

    }

    Bird(Bird* obj) : Animal(obj)
    {
        name = "Копия Bird из указателя" + obj->name;
        cout << "Конструктор Bird из указателя: " << name << endl;
    }

    Bird(Bird& obj) : Animal(obj)
    {
        name = "Копия Bird из ссылки" + obj.name;
        cout << "Конструктор Bird из ссылки: " << name << endl;
    }

    Bird(const Bird& obj) : Animal(obj)
    {
        name = "Копия Bird " + obj.name;
        cout << "Конструктор копирования Bird: " << name << endl;
    }

    //переопределяем метод move()
    void move() override
    {
        cout << " " << name << "Летает в небе. " << endl;
    }

    //виртуальный деструктор
    ~Bird() override
    {
        cout << "Деструктор Bird: " << name << endl;

    }

    //для проверки типа
    string getType()override
    {
        return "Bird";
    }

    bool isA(string type)override
    {
        return type == "Bird" || Animal::isA(type);

    }
};

//ФУНКЦИИ ПЕРЕДАЧИ ОБЪЕКТОВ
//три способа передачи объектов в функции

    //1) передача по значению - создаем копию объекта
void func1(Animal obj)
{
    cout << "Функция 1 работает с " << obj.name << endl;

}
//2) передача по указателя - передаем адрес объекта
void func2(Animal* obj)
{
    cout << "Функция 2 работает с " << obj->name << endl;

}

//3) передача по ссылке - передается сам объект
void func3(Animal& obj)
{
    cout << "Функция 3 работает с " << obj.name << endl;
}



//функции возврата объектов
Animal func1_return() //по значению
{
    Animal local("Локальное ");
    cout << "Функция создала " << local.name << endl;
    return local;
}

//вручную delete
Animal* func2_return() //по указателю
{
    Animal* local= new Animal("Указатель ");
    cout << "Функция создала " << local->name << endl;
    return local;
}

Animal& func3_return() //по ссылке
{
    static Animal staticObj ("Статическое ");
    cout << "Функция создала " << staticObj.name << endl;
    return staticObj;
}



//динамические объекты 
//утечка памяти- динамический объект не удаляется
Animal func4_return() //по значению
{
    Animal* dynamic = new Animal("Динамическая функция 4");
    cout << "Функция 4 создала: " << dynamic->name << endl;
    return *dynamic;
}

//вручную delete
Animal* func5_return() //по указателю
{
    Animal* dynamic = new Animal("Динамическая функция 5");
    cout << "Функция 5 создала: " << dynamic->name << endl;
    return dynamic;
}

//неправильный вариант использования, так как нельзя удалить динамический объект через ссылку
Animal& func6_return() //по ссылке
{
    Animal* dynamic = new Animal("Динамическая функция 6");
    cout << "Функция 6 создала: " << dynamic->name << endl;
    return *dynamic;

}

//демонстрационные функции 
//показываем перекрываемые и виртуальные методы
void demo_virual()
{
    cout << "1. Виртуальность и перекрытие методов" << endl;
    cout << string(60, '=') << endl;

    Animal animal("Просто животное");
    Dog dog("Бобик");
    Bird bird("Кеша");

    cout << "\n --- Обычные методы(speak) ---" << endl;
    cout << "animal.speak():" << endl;
    animal.speak();
    cout << "dog.speak():" << endl;
    dog.speak(); //перекрытый метод
    cout << "bird.speak():" << endl;
    bird.speak();

    cout << "\n --- Виртуальные методы(move) ---" << endl;
    cout << "animal.move():" << endl;
    animal.move();
    cout << "dog.move():" << endl;
    dog.move(); //переопределенный 
    cout << "bird.move():" << endl;
    bird.move();

    cout << "\n--- Внутренние вызовы (introduce) ---" << endl;
    cout << "dog.introduce():" << endl;
    dog.introduce();  // Внутри Animal::speak() но Dog::move()

    cout << "\n--- Через указатель Animal* ---" << endl;
    //вызов наследуемого метода
    Animal* ptr = &dog;
    cout << "Animal*->speak(): ";
    ptr->speak();  // Animal::speak()
    cout << "Animal*->move(): ";
    ptr->move();   // Dog::move() переопределенный виртуальный

}

//проверка типов getType() isA()

void  demo_type()
{
    cout << string(60, '=') << endl;
    cout << "2.Проверка типов" << endl;
    cout << string(60, '=') << endl;
    //создаем объекты разных типов
    Dog dog("Шарик");
    Bird bird("Чижик");
    Animal* animalPtr = &dog; //указатель animal указывает на dog 

    cout << "Точный тип объекта" << endl;
    cout <<"dog.getType: " << dog.getType() << endl; //Точный тип собаки
    cout<< "bird.getType: " << bird.getType() << endl; //точный тип птицы
    cout << "animalPtr->getType: "<<animalPtr->getType() << endl;//виртуальный


    //проверка принадлежности конкретному типу
    cout << "Проверка принадлежности к типу: " << endl;
    cout << dog.isA("Dog") << endl; //true
    cout << dog.isA("Animal") << endl; //является животным( то есть наследует) 
    cout << bird.isA("Dog") << endl; //false не является птицей

    //проверяем действительно ли объект является собакой 
    //приведение типов ВРУЧНУЮ
    if (animalPtr->isA("Dog"))
    {
        Dog* dogPtr = (Dog*)animalPtr; //прверили что animalPtr указывает на Dog - dogPtr указывает на тот же объект но как на Dog*
        dogPtr->speak(); //"Шарик говорит Гав-гав"

    }

    //приведение типов с dynamic_cast 
    //1- правильный вариант
    Dog* dynamicCast = dynamic_cast<Dog*>(animalPtr); //проверка на то действительно ли animalPtr указывает на dog
    if (dynamicCast) //проверяем указатель не является ли 
    {
        cout << "завершен" << endl;
        dynamicCast->speak();

    }

    //2-проверка неправильного приведения
    cout << "\n ---Попытка неправильного приведения---" << endl;
    Animal* birdPtr = &bird; //Animal указывает на bird
    Dog* badCast = dynamic_cast<Dog*>(birdPtr); //проверка на то действительно ли animalPtr указывает на dog. След-но результат nullptr
    if (!badCast)
    {
        cout << "Нельзя привести к Dog" << endl;

    }

}

//Передача объектов
void demo_passingobject()
{
    cout << "3. Передача объектов в функции" << endl;
    cout << string(60, '=') << endl;

    cout << "\n --- Передача Animal ---" << endl;
    Animal animal("Животное");
    cout << "Функция 1" << endl;
    func1(animal); //передача по значению
    cout << "Функция 2" << endl;
    func2(&animal); //передача по указателю
    cout << "Функция 3" << endl;
    func3(animal); //передача по ссылке

    cout << "\n --- Передача Dog---" << endl;
    Dog dog("Собака");
    cout << "Функция 1" << endl;
    func1(dog); //нестабильно
    cout << "Функция 2" << endl;
    func2(&dog);
    cout << "Функция 3" << endl;
    func3(dog);

    cout << "\n --- Передача Bird ---" << endl;
    Bird bird("Птица");
    cout << "Функция 1" << endl;
    func1(bird);
    cout << "Функция 2" << endl;
    func2(&bird);
    cout << "Функция 3" << endl;
    func3(bird);
}


//демонстрация возврата объектов 
void demo_returnobject()
{
    cout << "4.Возврат объектов из функций" << endl;
    cout << string(60, '=') << endl;

    //Возвращение по значению
    cout << "\n ---Объекты ---" << endl;
    cout << "Функция возврата 1: " << endl;
    Animal obj1 = func1_return();
    cout << "Получен: " << obj1.name << "безопасно " << endl;

  
    cout << "Функция возврата 2: " << endl;
    Animal* obj2 = func2_return();
    cout << "Получен: " << obj2->name  << endl;
    delete obj2;

   
    cout << "Функция возврата 3: " << endl;
    Animal& obj3 = func3_return();
    cout << "Получен: " << obj3.name << endl;


    cout << "\n ---Динамические объекты ---" << endl;
    cout << "Функция возврата 4: " << endl;
    Animal obj4 = func4_return();
    cout << "Получен: " << obj4.name  << endl;

    cout << "Функция возврата 5: " << endl;
    Animal* obj5 = func5_return();
    cout << "Получен: " << obj5->name  << endl;
    delete obj5;

    cout << "Функция возврата 6: " << endl;
    Animal& obj6 = func6_return();
    cout << "Получен: " << obj6.name  << endl;//не можем удалить объект так как у нас только ссылка
}


void demo_smartpointers()
{
    cout << "5. Умные указатели" << endl;
    cout << string(60, '=') << endl;

    cout << " \n--- Умные указатели:unique_ptr ---" << endl;
    {
        unique_ptr<Dog> uniqueDog(new Dog("Необычная собака"));
        cout << "Создана " << uniqueDog->name << endl;

        unique_ptr<Dog> moveDog = move(uniqueDog);
        cout << "Перемещен " << moveDog->name << endl;

        moveDog->speak();
        moveDog->move();

    }


    cout << "\n--- shared ptr --- " << endl;
    {
        shared_ptr<Animal> sharedAnimal(new Dog("Общая собака"));
        cout << "Создана " << sharedAnimal->name << endl;
        cout << "Подсчет: " << sharedAnimal.use_count() << endl;

        shared_ptr <Animal> copy1 = sharedAnimal;
        cout << "Счетчик как скопировали: " << sharedAnimal.use_count() << endl;

        //работа с объектом
        sharedAnimal->speak(); //вызовет Animal speak
        sharedAnimal->move(); //вызовет Dog move - полиморфизм

    }
}

//вызов виртуальных деструкторов
    void demo_virtualdestructors()
    {
        cout << "6. Виртуальные деструкторы и конструкторы:" << endl;
        cout << string(60, '=') << endl;

        cout << "Создаем Dog через Animal* " << endl;

        //виртуальные деструкторы
        Animal* animal = new Dog("Динамическая собака");
        delete animal; //вызываются Dog, Animal благодаря виртуальности

    }

int main()
{
    cout << "Лабароторная работа 5" << endl;

    demo_virual();
    demo_type();
    demo_passingobject();
    demo_returnobject();
    demo_smartpointers();
    demo_virtualdestructors();
    cout << "Конец" << endl;
    cout << string(60, '=') << endl;
    return 0;

}