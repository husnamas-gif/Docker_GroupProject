FROM gcc:12
WORKDIR /app
COPY client.c .
RUN gcc client.c -o client
CMD ["./client"]
