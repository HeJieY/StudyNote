students = [
    {"名字": "zs", "年龄": 18, "成绩": 87},
    {"名字": "ls", "年龄": 19, "成绩": 92},
    {"名字": "ww", "年龄": 18, "成绩": 93},
    {"名字": "zl", "年龄": 18, "成绩": 87}
]

students.sort(key=lambda x: x["成绩"], reverse=True)

print("排序后学生信息：")
for stu in students:
    print(f"姓名:{stu['名字']}, 年龄:{stu['年龄']}, 成绩:{stu['成绩']}")

scores = [stu["成绩"] for stu in students]  
avg = sum(scores) / len(scores)
print(f"\n所有成绩：{scores}")
print(f"平均分：{avg:.1f}")