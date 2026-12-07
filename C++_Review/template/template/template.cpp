#include<iostream>

//1. 函数模板
//函数模板事实上写的不是一个函数，模板写了之后后面被调用的函数编译器会根据模板自动生成函数
template<typename T,typename K>
void test1(const T& x,const K& y)
{
	//printf("%d\n", x + y);
}
//2. 非类型模板参数:模板中
template<class T,int N>// 这把N与某一个类型绑定在一起，同时把运行期做的事提前到了编译器，加快了程序运行速度
class Test
{
	int arr[N];
};
//3. 特化,分为全特化和偏特化，指的是给模板生成一个特列让满足特列的模板先去走那个模板
//特化相当于个满足参数条件的类或函数进行特殊化处理，它们甚至可以做到同类不同成员(其实已经不是一个类了)
template<class T>
class A
{
public:
	int c;
	T x;
	A() 
	{
		printf("A()\n");
	}
};

template<>
class A<int>
{
public:
	int x;
	A()
	{
		printf("A<int>");
	}
};
//偏特化
template<class T1, class T2>
class B
{
public:
	B()
	{
		printf("B");
	}
};
template<class T1>
class B<T1,char>
{
public:
	B()
	{
		printf("B<T1,char>");
	}
};
// 特化函数
template<typename  T>
int Fun(const T& a,const T& b)
{
	printf("const T& a,const T& b\n");
}
template<>
int Fun<double>(const double& a, const double& b)
{

}
//template<>
//int Fun<double*>(const double*& a, const double*& b)//这样写会报错,引用的是指针的别名,const
//{
//
//
//}
//原函数const修饰的是a的引用也就是a本身不可以被改,也就是指针不可以被改
template<>
int Fun<double*>(double* const& a,double* const& b)
{
	
}

//为什么不要把模板声明与定义分开呢?
//预处理->编译->汇编->连接
//.h->包含了一个模板声明,x.cpp包含了一个模板的定义,y.cpp包含了x.cpp和.h文件
//.h告诉编译器有一个模板,x.cpp有定义但是没有实例化内容啊,无法实例化,y.cpp在编译器找不到函数的定义只能等待去链接
int main()
{
	//A<int> a;
	//A<char> b;
	B<int, int> a;
	B<int, char> b;
	return 0;
}
