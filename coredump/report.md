1. Открыл дамп: ```gdb -q ./with_core coredump```, отключил пагинацию (```set pagination off```).
2. ```info locals``` в ```main``` показал нужные переменные (в частности ```hashmap```). Через ```print hashmap._M_h._M_bucket_count``` узнал, что таблица использует 7 бакетов
3. У ```std::unordered_map``` из libstdc++ все элементы лежат в ```std::__detail::_Hash_node```. Значение хранится в ```node + sizeof(std::__detail::_Hash_node_base)```
4. Прямо в GDB создал вспомогательные выражения: ```set $node = (char*)<address>```, ```set $pair = (std::pair<int const, std::vector<int>>*)($node + 8)```
5. По массиву ```_M_buckets``` посмотрел указатели на неповреждённые бакеты. Адрес 0x55d36f7b7fa0 содержал ключ 8888
6. Для этого узла взял вектор: ```set $vec = &$pair->second```, затем распечатал элементы: ```print $vec->_M_impl._M_start[i]```
7. Получил ```hashmap[8888] = {1254516933, 1257973910, 1938010846}```
