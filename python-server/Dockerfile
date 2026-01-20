FROM python:3.9
WORKDIR /app
COPY server.py .
RUN pip install mysql-connector-python
CMD ["python", "-u", "server.py"]

