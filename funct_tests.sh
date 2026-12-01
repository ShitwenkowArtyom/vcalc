#!/bin/bash
LOG=test.log
SRVLOG=server.log          
: > $LOG
: > $SRVLOG
PORT=33333
BASE=base.conf
TOTAL=11
PASSED=0
printf 'user:P@ssW0rd\n' > $BASE

if [ ! -x ./server ]; then
    echo "Файл ./server не найден. Сначала собери сервер: make"
    exit 1
fi

trap 'kill $SRV 2>/dev/null; rm -f $SRVLOG' EXIT

# --- оформление лога ---
sep()  { echo "------------------------------------------------------------" >> $LOG; }
head_test() { sep; echo "ТЕСТ $1: $2" >> $LOG; sep; }
put()  { sed 's/^/    /' >> $LOG; }
flush() { echo "Журнал сервера:" >> $LOG; put < $SRVLOG; : > $SRVLOG; }
itog() {
    if [ "$1" -eq 0 ]; then
        echo "Итог: Пройден" >> $LOG
        PASSED=$((PASSED+1))
    else
        echo "Итог: НЕ ПРОЙДЕН" >> $LOG
    fi
}

# --- клиент (встроен, отдельного файла нет) ---
client() {
    python3 - "$@" <<'PY'
import socket, struct, hashlib, sys
port = int(sys.argv[1]); login = sys.argv[2]; password = sys.argv[3]
mode = sys.argv[4] if len(sys.argv) > 4 else "10,20,30,40"
salt = "4F9C429F5C6884DB"
h = hashlib.sha1((salt + password).encode()).hexdigest().upper()
def recvn(s, n):
    d = b""
    while len(d) < n:
        p = s.recv(n - len(d))
        if not p: break
        d += p
    return d
try:
    s = socket.create_connection(("127.0.0.1", port), timeout=5)
except OSError as e:
    print("connection error:", e); sys.exit(1)
s.sendall((login + salt + h).encode())
buf = b""
while buf not in (b"OK", b"ERR"):
    p = s.recv(1)
    if not p: break
    buf += p
print("auth:", buf.decode())
if buf != b"OK":
    s.close(); sys.exit(0)
if mode == "none":
    s.close(); sys.exit(0)
if mode == "empty": vec = []
elif mode == "big": vec = [7] * 100000
else: vec = [int(x) for x in mode.split(",")]
s.sendall(struct.pack("<I", 1))
s.sendall(struct.pack("<I", len(vec)))
if vec:
    s.sendall(struct.pack("<%di" % len(vec), *vec))
    print("count:", struct.unpack("<I", recvn(s, 4))[0])
    print("result:", struct.unpack("<i", recvn(s, 4))[0])
s.close()
PY
}

start_server() {
    ./server --run -p $1 -b $BASE -l $SRVLOG >> $LOG 2>&1 &
    SRV=$!
    sleep 0.5
    if ! kill -0 $SRV 2>/dev/null; then
        echo "Не удалось запустить сервер (порт занят?). Смотри $LOG"
        exit 1
    fi
}
stop_server() {
    kill $SRV 2>/dev/null
    wait $SRV 2>/dev/null
}

sep
echo "ФУНКЦИОНАЛЬНОЕ ТЕСТИРОВАНИЕ vcalc" >> $LOG
sep
echo "Обозначения в журнале сервера:" >> $LOG
echo "    [INFO]         - информационное сообщение" >> $LOG
echo "    [NOT CRITICAL] - некритическая ошибка (соединение закрыто, сервер работает)" >> $LOG
echo "    [CRITICAL]     - критическая ошибка" >> $LOG

head_test 1 "Вывод справки без параметров"
out=$(./server 2>&1); code=$?
echo "Вывод программы:" >> $LOG; echo "$out" | put
echo "Код возврата: $code" >> $LOG
if [ $code -eq 0 ] && grep -q "Usage:" <<<"$out"; then itog 0; else itog 1; fi

head_test 2 "Вывод справки с ключом -h"
out=$(./server -h 2>&1); code=$?
echo "Вывод программы:" >> $LOG; echo "$out" | put
echo "Код возврата: $code" >> $LOG
if [ $code -eq 0 ] && grep -q "Usage:" <<<"$out"; then itog 0; else itog 1; fi

head_test 3 "Неверный параметр"
out=$(./server --run -x 2>&1); code=$?
echo "Вывод программы:" >> $LOG; echo "$out" | put
echo "Код возврата: $code" >> $LOG
if [ $code -eq 1 ] && grep -q "Unknown option" <<<"$out"; then itog 0; else itog 1; fi

head_test 4 "Отсутствие файла базы"
out=$(./server --run -b notfound.conf -l $SRVLOG 2>&1); code=$?
echo "Вывод программы:" >> $LOG; echo "$out" | put
echo "Код возврата: $code" >> $LOG
flush
if [ $code -eq 1 ] && grep -q "Cannot open auth base file" <<<"$out"; then itog 0; else itog 1; fi

head_test 5 "Корректная работа с клиентом"
start_server $PORT
out=$(client $PORT user P@ssW0rd 2>&1)
echo "Вывод клиента:" >> $LOG; echo "$out" | put
stop_server
flush
if grep -q "result: 25" <<<"$out"; then itog 0; else itog 1; fi

head_test 6 "Неверный пароль"
start_server $PORT
bad=$(client $PORT user wrongpass 2>&1)
good=$(client $PORT user P@ssW0rd 2>&1)
stop_server
echo "Клиент с неверным паролем:" >> $LOG; echo "$bad" | put
echo "Клиент с верным паролем:" >> $LOG; echo "$good" | put
flush
if grep -q "auth: ERR" <<<"$bad" && grep -q "result: 25" <<<"$good"; then itog 0; else itog 1; fi

head_test 7 "Ошибка соединения (сервер не запущен)"
out=$(client $PORT user P@ssW0rd 2>&1); code=$?
echo "Вывод клиента:" >> $LOG; echo "$out" | put
echo "Код возврата клиента: $code" >> $LOG
if [ $code -eq 1 ] && grep -q "connection error" <<<"$out"; then itog 0; else itog 1; fi

head_test 8 "Пустой вектор (некритическая ошибка)"
start_server $PORT
client $PORT user P@ssW0rd empty >> $LOG 2>&1
good=$(client $PORT user P@ssW0rd 2>&1)
stop_server
echo "Клиент после сбойного соединения:" >> $LOG; echo "$good" | put
flush
if grep -q "Bad vector size" $LOG && grep -q "result: 25" <<<"$good"; then itog 0; else itog 1; fi

head_test 9 "Устойчивость (20 запусков)"
ok=0
for i in $(seq 1 20); do
    ./server --run -p 44444 -b $BASE -l $SRVLOG >> $LOG 2>&1 &
    P=$!
    sleep 0.2
    if kill -0 $P 2>/dev/null; then ok=$((ok+1)); fi
    kill $P 2>/dev/null
    wait $P 2>/dev/null
done
: > $SRVLOG
echo "Сервер успешно запущен $ok раз из 20" >> $LOG
if [ $ok -eq 20 ]; then itog 0; else itog 1; fi

head_test 10 "Нагрузка (10 клиентов)"
start_server $PORT
pids=""
for i in $(seq 1 10); do
    client $PORT user P@ssW0rd >> $LOG 2>&1 &
    pids="$pids $!"
done
wait $pids
n=$(grep -c 'Session finished' $SRVLOG)
echo "Записей Session finished: $n" >> $LOG
good=$(client $PORT user P@ssW0rd 2>&1)
echo "Контрольный клиент:" >> $LOG; echo "$good" | put
stop_server
flush
if [ "$n" -eq 10 ] && grep -q "result: 25" <<<"$good"; then itog 0; else itog 1; fi

head_test 11 "Объемные данные (100000 элементов)"
start_server $PORT
out=$(client $PORT user P@ssW0rd big 2>&1)
stop_server
echo "Вывод клиента:" >> $LOG; echo "$out" | put
flush
if grep -q "result: 7" <<<"$out"; then itog 0; else itog 1; fi

sep
echo "ВСЕГО ТЕСТОВ: $TOTAL, ПРОЙДЕНО: $PASSED" >> $LOG
sep
rm -f $SRVLOG
