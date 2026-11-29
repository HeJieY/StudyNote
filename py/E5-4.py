class Student:
    def __init__(self,name,year):
        self.name = name
        self.year = year
        self.grades = []
    def add_grade(self,grade):
        if isinstance(grade,Grade):
            self.grades.append(grade)
        else:
            pass
    def get_average(self):
        average = 0
        for item in self.grades:
            average += item.get_score()
        return average / len(self.grades)
    def has_no_pass(self):
        flag = False
        for item in self.grades:
            if item.get_score() < Grade.passing:
                flag = True
        return flag
class Grade:
    passing = 60
    def __init__(self,score):
        self.score = score
    def is_passing(self):
        return self.score > Grade.passing
    def get_score(self):
        return self.score

g1 = Grade(100)
g2 = Grade(90)
g3 = Grade(85)
g4 = Grade(88)
g5 = Grade(70)
s = Student("Jerry","五年级")
s.add_grade(g1)
s.add_grade(g2)
s.add_grade(g3)
s.add_grade(g4)
s.add_grade(g5)
print(f"平均成绩:{s.get_average()},是否有不及格:{s.has_no_pass()}")


