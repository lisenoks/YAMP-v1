Языки и методы программирования. Вариант 1
Позиции указаны в формате строка:столбец. Нумерация с 1.

=== Хеш-таблица лексем ===
Тип лексемы | Лексема | Индекс в хеш-таблице
ключевое слово (int) | int | 0
идентификатор (id_name) | Calculate | 1
разделитель (() | ( | 2
разделитель ()) | ) | 3
разделитель ({) | { | 4
идентификатор (id_name) | a | 5
разделитель (,) | , | 6
идентификатор (id_name) | b | 7
идентификатор (id_name) | c | 8
идентификатор (id_name) | result | 9
идентификатор (id_name) | Aa | 10
идентификатор (id_name) | BB | 11
разделитель (;) | ; | 12
ключевое слово (float) | float | 13
идентификатор (id_name) | scaled | 14
идентификатор (id_name) | shifted | 15
оператор (=) | = | 16
целая константа (int_num) | 10 | 17
целая константа (int_num) | 3 | 18
целая константа (int_num) | 2 | 19
оператор (-) | - | 20
ключевое слово (itof) | itof | 21
оператор (+) | + | 22
вещественная константа (float_num) | 2.5 | 23
вещественная константа (float_num) | 0.5 | 24
ключевое слово (ftoi) | ftoi | 25
ключевое слово (return) | return | 26
разделитель (}) | } | 27

=== Последовательность токенов ===
Позиция | Тип | Лексема | Индекс
1:1 | int | int | 0
1:5 | id_name | Calculate | 1
1:14 | ( | ( | 2
1:15 | ) | ) | 3
1:17 | { | { | 4
2:5 | int | int | 0
2:9 | id_name | a | 5
2:10 | , | , | 6
2:12 | id_name | b | 7
2:13 | , | , | 6
2:15 | id_name | c | 8
2:16 | , | , | 6
2:18 | id_name | result | 9
2:24 | , | , | 6
2:26 | id_name | Aa | 10
2:28 | , | , | 6
2:30 | id_name | BB | 11
2:32 | ; | ; | 12
3:5 | float | float | 13
3:11 | id_name | scaled | 14
3:17 | , | , | 6
3:19 | id_name | shifted | 15
3:26 | ; | ; | 12
4:5 | id_name | a | 5
4:7 | = | = | 16
4:9 | int_num | 10 | 17
4:11 | ; | ; | 12
5:5 | id_name | b | 7
5:7 | = | = | 16
5:9 | int_num | 3 | 18
5:10 | ; | ; | 12
6:5 | id_name | c | 8
6:7 | = | = | 16
6:9 | int_num | 2 | 19
6:10 | ; | ; | 12
7:5 | id_name | Aa | 10
7:8 | = | = | 16
7:10 | id_name | a | 5
7:12 | - | - | 20
7:14 | id_name | b | 7
7:16 | - | - | 20
7:18 | id_name | c | 8
7:19 | ; | ; | 12
8:5 | id_name | BB | 11
8:8 | = | = | 16
8:10 | ( | ( | 2
8:11 | id_name | a | 5
8:13 | - | - | 20
8:15 | id_name | b | 7
8:16 | ) | ) | 3
8:18 | - | - | 20
8:20 | id_name | c | 8
8:21 | ; | ; | 12
9:5 | id_name | scaled | 14
9:12 | = | = | 16
9:14 | itof | itof | 21
9:18 | ( | ( | 2
9:19 | id_name | Aa | 10
9:22 | + | + | 22
9:24 | id_name | BB | 11
9:26 | ) | ) | 3
9:27 | ; | ; | 12
10:5 | id_name | shifted | 15
10:13 | = | = | 16
10:15 | id_name | scaled | 14
10:22 | - | - | 20
10:24 | ( | ( | 2
10:25 | float_num | 2.5 | 23
10:29 | + | + | 22
10:31 | float_num | 0.5 | 24
10:34 | ) | ) | 3
10:35 | ; | ; | 12
11:5 | id_name | result | 9
11:12 | = | = | 16
11:14 | ftoi | ftoi | 25
11:18 | ( | ( | 2
11:19 | id_name | shifted | 15
11:26 | ) | ) | 3
11:28 | + | + | 22
11:30 | id_name | c | 8
11:31 | ; | ; | 12
12:5 | return | return | 26
12:12 | id_name | result | 9
12:18 | ; | ; | 12
13:1 | } | } | 27
14:1 | конец файла | <конец файла> | -

=== Дерево разбора ===
Function
  Begin
    Type
      int "int" [1:1]
    FunctionName
      Id
        id_name "Calculate" [1:5]
    ( "(" [1:14]
    ) ")" [1:15]
    { "{" [1:17]
  Descriptions
    Descr
      Type
        int "int" [2:5]
      VarList
        Id
          id_name "a" [2:9]
        , "," [2:10]
        VarList
          Id
            id_name "b" [2:12]
          , "," [2:13]
          VarList
            Id
              id_name "c" [2:15]
            , "," [2:16]
            VarList
              Id
                id_name "result" [2:18]
              , "," [2:24]
              VarList
                Id
                  id_name "Aa" [2:26]
                , "," [2:28]
                VarList
                  Id
                    id_name "BB" [2:30]
      ; ";" [2:32]
    Descriptions
      Descr
        Type
          float "float" [3:5]
        VarList
          Id
            id_name "scaled" [3:11]
          , "," [3:17]
          VarList
            Id
              id_name "shifted" [3:19]
        ; ";" [3:26]
  Operators
    Op
      Id
        id_name "a" [4:5]
      = "=" [4:7]
      Expr
        SimpleExpr
          Const
            int_num "10" [4:9]
      ; ";" [4:11]
    Operators
      Op
        Id
          id_name "b" [5:5]
        = "=" [5:7]
        Expr
          SimpleExpr
            Const
              int_num "3" [5:9]
        ; ";" [5:10]
      Operators
        Op
          Id
            id_name "c" [6:5]
          = "=" [6:7]
          Expr
            SimpleExpr
              Const
                int_num "2" [6:9]
          ; ";" [6:10]
        Operators
          Op
            Id
              id_name "Aa" [7:5]
            = "=" [7:8]
            Expr
              SimpleExpr
                Id
                  id_name "a" [7:10]
              - "-" [7:12]
              Expr
                SimpleExpr
                  Id
                    id_name "b" [7:14]
                - "-" [7:16]
                Expr
                  SimpleExpr
                    Id
                      id_name "c" [7:18]
            ; ";" [7:19]
          Operators
            Op
              Id
                id_name "BB" [8:5]
              = "=" [8:8]
              Expr
                SimpleExpr
                  ( "(" [8:10]
                  Expr
                    SimpleExpr
                      Id
                        id_name "a" [8:11]
                    - "-" [8:13]
                    Expr
                      SimpleExpr
                        Id
                          id_name "b" [8:15]
                  ) ")" [8:16]
                - "-" [8:18]
                Expr
                  SimpleExpr
                    Id
                      id_name "c" [8:20]
              ; ";" [8:21]
            Operators
              Op
                Id
                  id_name "scaled" [9:5]
                = "=" [9:12]
                Expr
                  SimpleExpr
                    itof "itof" [9:14]
                    ( "(" [9:18]
                    Expr
                      SimpleExpr
                        Id
                          id_name "Aa" [9:19]
                      + "+" [9:22]
                      Expr
                        SimpleExpr
                          Id
                            id_name "BB" [9:24]
                    ) ")" [9:26]
                ; ";" [9:27]
              Operators
                Op
                  Id
                    id_name "shifted" [10:5]
                  = "=" [10:13]
                  Expr
                    SimpleExpr
                      Id
                        id_name "scaled" [10:15]
                    - "-" [10:22]
                    Expr
                      SimpleExpr
                        ( "(" [10:24]
                        Expr
                          SimpleExpr
                            Const
                              float_num "2.5" [10:25]
                          + "+" [10:29]
                          Expr
                            SimpleExpr
                              Const
                                float_num "0.5" [10:31]
                        ) ")" [10:34]
                  ; ";" [10:35]
                Operators
                  Op
                    Id
                      id_name "result" [11:5]
                    = "=" [11:12]
                    Expr
                      SimpleExpr
                        ftoi "ftoi" [11:14]
                        ( "(" [11:18]
                        Expr
                          SimpleExpr
                            Id
                              id_name "shifted" [11:19]
                        ) ")" [11:26]
                      + "+" [11:28]
                      Expr
                        SimpleExpr
                          Id
                            id_name "c" [11:30]
                    ; ";" [11:31]
  End
    return "return" [12:5]
    Id
      id_name "result" [12:12]
    ; ";" [12:18]
    } "}" [13:1]

=== Диагностика ===
Лексических: 0 | Синтаксических: 0 | Семантических: 0
Ошибок нет.

=== Постфиксная запись ===
Calculate int FUNC
a int DECL
b int DECL
c int DECL
result int DECL
Aa int DECL
BB int DECL
scaled float DECL
shifted float DECL
a 10 =
b 3 =
c 2 =
Aa a b c - - =
BB a b - c - =
scaled Aa BB + itof =
shifted scaled 2.5 0.5 + - =
result shifted ftoi c + =
result return
END
