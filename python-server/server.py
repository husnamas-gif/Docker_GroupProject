import mysql.connector
import time

db = mysql.connector.connect(
    host="mysql-db",
    user="root",
    password="root123",
    database="socketdb"
)

cursor = db.cursor()

print("Python server started. Updating user points every 30 seconds...")

while True:
    cursor.execute("""
        UPDATE user_points
        SET points = points + 1,
            datetime_stamp = NOW()
    """)
    db.commit()
    print("UPDATE committed ✅")
    time.sleep(30)
