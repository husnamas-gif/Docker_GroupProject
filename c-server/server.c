#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <mysql/mysql.h>

#define PORT 5002

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};
    char response[1024];

    // ================= MySQL connection =================
    MYSQL *conn = mysql_init(NULL);

    if (!mysql_real_connect(
        conn,
        "mysql-db",     // 🔥 MUST be container name
        "root",
        "root123",
        "socketdb",
        3306,
        NULL,
        0)) {
        printf("MySQL connection failed: %s\n", mysql_error(conn));
        return 1;
    }

    printf("Connected to MySQL successfully\n");
mysql_query(conn,
    "INSERT IGNORE INTO user_points (user, points, datetime_stamp) "
    "VALUES ('user_c', 0, NOW())");

    // ================= Socket setup =================
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 3);

    // ================= Background update loop =================
    if (fork() == 0) {
        while (1) {
            mysql_query(conn,
                "UPDATE user_points "
                "SET points = points + 1, datetime_stamp = NOW() "
                "WHERE user = 'user_c'");
            sleep(30);
        }
    }

    // ================= Client handling =================
    while (1) {
        new_socket = accept(server_fd, (struct sockaddr *)&address,
                            (socklen_t *)&addrlen);

        memset(buffer, 0, sizeof(buffer));
        read(new_socket, buffer, sizeof(buffer));

        if (strcmp(buffer, "GET") == 0) {
            mysql_query(conn,
                "SELECT points FROM user_points WHERE user = 'user_c'");
            MYSQL_RES *res = mysql_store_result(conn);
            MYSQL_ROW row = mysql_fetch_row(res);

            if (row) {
                sprintf(response, "%s", row[0]);
                send(new_socket, response, strlen(response), 0);
            }

            mysql_free_result(res);
        }

        close(new_socket);
    }

    mysql_close(conn);
    return 0;
}
