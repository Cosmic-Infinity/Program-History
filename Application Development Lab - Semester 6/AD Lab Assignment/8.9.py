import pandas as pd

data = {"Name": ['Amit','Rina','Suman'], "Average": [78,45,62]}
df = pd.DataFrame(data)

grades = []
for x in df["Average"]:
    if x >= 75:
        grades.append("A")
    elif x >= 60:
        grades.append("B")
    elif x >= 50:
        grades.append("C")
    else:
        grades.append("Fail")

df["Grade"] = grades


for i in range(len(df)):
    print(df.loc[i,"Name"], df.loc[i,"Grade"])