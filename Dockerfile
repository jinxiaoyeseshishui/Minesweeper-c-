FROM frolvlad/alpine-gcc

WORKDIR /app

RUN apk add --no-cache g++

COPY . .

RUN g++ -o minesweeper Minesweeper.cpp

CMD ["./minesweeper"]