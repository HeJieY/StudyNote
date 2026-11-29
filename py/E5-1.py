# __qualname__:限定名称是一个由编译器自动生成的属性，是一个字符串，抽象的来它表示的一个对象从模块到对象的完整路径，各作用域之间使用.来连接
# python中一切都是对象

class Animal:
    def fun1(self):
        pass
    @classmethod
    def fun2(cls):
        pass
    @staticmethod
    def fun3():
        pass
def fun(*args):
    method_count = 0
    class_method = 0
    fun_method = 0
    for item in args:
        if isinstance(item,Animal):
            class_method+=1
        elif hasattr(item,"__qualname__") and item.__qualname__.startswith("Animal."):
            method_count+=1
        else:
            fun_method+=1
    print(f"方法个数:{fun_method},类个数{class_method},类方法个数{method_count}")
def test_fun():
    pass
animal = Animal()
fun(animal,animal,animal,animal.fun1(),animal.fun2(),animal.fun3(),test_fun())
