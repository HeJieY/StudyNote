import copy

# 原始角色配置
original_role = {
    "name": "战士小张",
    "base_level": 10,
    "equipment": ["铁剑", "皮甲", "木盾"],
    "skills": {"fireball": 3, "heal": 2}
}

# 三种"保存配置"方式
saved_by_assign = original_role                    # 赋值（引用同一对象）
saved_shallow = original_role.copy()               # 浅拷贝
saved_deep = copy.deepcopy(original_role)          # 深拷贝

# 打印保存前的状态
print("=== 保存后、修改前的三个副本 ===")
print(f"赋值副本：{saved_by_assign}")
print(f"浅拷贝副本：{saved_shallow}")
print(f"深拷贝副本：{saved_deep}")

# 操作A：修改基础信息（不可变类型)
print("\n=== 操作A：修改基础信息 ===")
original_role["name"] = "战士小李"
original_role["base_level"] = 20

print(f"赋值副本 name={saved_by_assign['name']}, base_level={saved_by_assign['base_level']}")
print(f"浅拷贝副本 name={saved_shallow['name']}, base_level={saved_shallow['base_level']}")
print(f"深拷贝副本 name={saved_deep['name']}, base_level={saved_deep['base_level']}")

# 操作B：修改动态属性（可变类型）
print("\n=== 操作B：修改动态属性 ===")
original_role["equipment"].append("屠龙刀")
original_role["skills"]["fireball"] = 5
original_role["skills"]["iceblast"] = 1

print(f"赋值副本 equipment={saved_by_assign['equipment']}")
print(f"赋值副本 skills={saved_by_assign['skills']}")
print(f"浅拷贝副本 equipment={saved_shallow['equipment']}")
print(f"浅拷贝副本 skills={saved_shallow['skills']}")
print(f"深拷贝副本 equipment={saved_deep['equipment']}")
print(f"深拷贝副本 skills={saved_deep['skills']}")