menu = {}

def add_category():
    cat = input("请输入要添加的分类名称：")
    if cat in menu:
        print(f"分类「{cat}」已存在")
    else:
        menu[cat] = {}
        print(f"分类「{cat}」添加成功")

def delete_category():
    cat = input("请输入要删除的分类名称：")
    if cat in menu:
        del menu[cat]
        print(f"分类「{cat}」及其所有菜品已删除")
    else:
        print(f"分类「{cat}」不存在")

def add_dish():
    cat = input("请输入分类名称：")
    if cat not in menu:
        print(f"分类「{cat}」不存在，请先添加分类")
        return
    name = input("请输入菜品名称：")
    price = float(input("请输入价格："))
    rating = float(input("请输入评分(0-5)："))
    menu[cat][name] = {"price": price, "rating": rating}
    print(f"菜品「{name}」添加成功")

def delete_dish():
    cat = input("请输入分类名称：")
    name = input("请输入要删除的菜品名称：")
    if cat in menu and name in menu[cat]:
        del menu[cat][name]
        print(f"菜品「{name}」已删除")
    elif cat not in menu:
        print(f"分类「{cat}」不存在")
    else:
        print(f"菜品「{name}」不存在")

def modify_dish():
    cat = input("请输入分类名称：")
    name = input("请输入菜品名称：")
    if cat not in menu or name not in menu[cat]:
        print("分类或菜品不存在")
        return
    print(f"当前信息：价格={menu[cat][name]['price']}，评分={menu[cat][name]['rating']}")
    print("1.修改价格  2.修改评分  3.都修改")
    choice = input("请选择：")
    if choice == "1":
        menu[cat][name]["price"] = float(input("请输入新价格："))
    elif choice == "2":
        menu[cat][name]["rating"] = float(input("请输入新评分："))
    elif choice == "3":
        menu[cat][name]["price"] = float(input("请输入新价格："))
        menu[cat][name]["rating"] = float(input("请输入新评分："))
    print("修改成功")

def query_dish():
    cat = input("请输入分类名称：")
    name = input("请输入菜品名称：")
    if cat in menu and name in menu[cat]:
        info = menu[cat][name]
        print(f"菜品：「{name}」 价格：{info['price']}元 评分：{info['rating']}")
    else:
        print("分类或菜品不存在")

def sort_by_rating():
    if not menu:
        print("菜单为空")
        return
    for cat, dishes in menu.items():
        if not dishes:
            print(f"\n【{cat}】暂无菜品")
            continue
        sorted_dishes = sorted(dishes.items(), key=lambda x: x[1]["rating"], reverse=True)
        top_list = "、".join([f"{name}({info['rating']})" for name, info in sorted_dishes])
        print(f"\n【{cat}】按评分排序：{top_list}")

def main():
    while True:
        print("\n" + "=" * 40)
        print("餐厅菜单管理系统")
        print("=" * 40)
        print("1.添加分类  2.删除分类  3.添加菜品  4.删除菜品")
        print("5.修改菜品  6.查询菜品  7.按评分排序  0.退出")
        print("=" * 40)
        choice = input("请选择操作：")

        if choice == "1":
            add_category()
        elif choice == "2":
            delete_category()
        elif choice == "3":
            add_dish()
        elif choice == "4":
            delete_dish()
        elif choice == "5":
            modify_dish()
        elif choice == "6":
            query_dish()
        elif choice == "7":
            sort_by_rating()
        elif choice == "0":
            print("再见")
            break
        else:
            print("无效选择，请重试")

main()
