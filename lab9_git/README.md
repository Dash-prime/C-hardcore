
# Лабораторная работа №9. Git 

**Репозиторий:** https://github.com/Dash-prime/C-hardcore

**Рабочая папка:** [`lab9_git`](.)

Основная ветка называется `main`, а не `master`.

## Оценка "3": Работа с sort.c, статусом, историей и коммитами

### 1. Определение текущей ветки
```
git status
```

![ss](screenshots/screenshot1.PNG)

Показана текущая ветка `main` и состояние рабочего каталога.

### 2. Журнал коммитов
```
git log
```

![ss](screenshots/screenshot2.PNG)

Выведен список предыдущих коммитов репозитория.

### 3. Создание файла `sort.c` и код функции сортировки/
```
void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }
}
```

Создал `sort.c` через `nano` и функцию внутри файла.

### 4. Как сейчас выглядит вывод `git status`

![ss](screenshots/screenshot3.PNG)

`sort.c` отображается в `untracked files`

### 5. Добавление файла в `stage` (`add`)
```
git add sort.c
```
![ss](screenshots/screenshot4.PNG)

`sort.c` добавлен в `stage`

### 6. Как сейчас выглядит `git status`

![ss](screenshots/screenshot5.jpeg)

`sort.c` перешёл в `Changes to be commited`

### 7. Коммит файла в репозиторий
```
git commit -m "Files"
```
![ss](screenshots/screenshot6.PNG)

Изменения сохранены в репозитории

### 8. Как сейчас выглядит `git status`

![ss](screenshots/screenshot7.PNG)

nothing to commit, working tree clean(изменений нет)

### 9. Добавление комментария в этот же файл
```
echo "Yes, Future!" >> sort.c
```
![ss](screenshots/screenshot8.PNG)

В конец `sort.c` добавлена строка с комментарием.

### 10. Как сейчас выглядит `git status`

![ss](screenshots/screenshot9.PNG)

Файл `sort.c` отмечен как изменённый (`modified`)

### 11-12. Добавление файла в `stage`, проверка `git status`

![ss](screenshots/screenshot10.PNG)

Файл перешёл в `Changes to be committed`

### 13. Повторное изменение файла
```
echo "Always ready to make some noise" >> sort.с
```
![ss](screenshots/screenshot11.PNG)

Изменённый `sort.c`

### 14-15. Коммит и как сейчас выглядит `status`, `log`
```
git commit -m "files"
```
![ss](screenshots/screenshot12.PNG)
![ss](screenshots/screenshot13.PNG)

### 16. Добавление в stage и коммит
```
git add .
```
```
git commit -m "files"
```
![ss](screenshots/screenshot14.PNG)

Правка добавлена в `stage`

### 17. Запушим на удаленный репо (git push)

`git push`

![ss](screenshots/screenshot15.PNG)

Коммиты отправлены на гитхаб.

---
## Оценка "3": Ветки

### 1. Используя `git checkout -b mybranch` создаю новую ветку с именем `mybranch`.
```
git checkout -b mybranch
```
![ss](screenshots/screenshot16.PNG)

Проверен список веток и подтверждено переключение на `mybranch`.

### 2-3. `git branch`, `git checkout mybranch`
Снова использую `git branch`, а затем `git checkout mybranch`, чтобы увидеть и переключиться на новую ветку.
```
git branch
```
```
git checkout mybranch
```

![ss](screenshots/screenshot17.PNG)

### 4. Как изменяется вывод `git status` при переключении между `main` и новой веткой

Вывод на ветке `main`:

![ss](screenshots/screenshot19.PNG)

Вывод на ветке `mybranch`:

![ss](screenshots/screenshot20.PNG)

Изменилось имя текущей рабочей ветки

### 5-7. file1.txt
Убедившись, что я нахожусь на ветке `mybranch`, создаю файл с именем `file1.txt` и записываю в него свое имя. Затем коммит:
```
echo "Константин" > file1.txt
```

```
git add .
```

```
git commit -m "files"
```
![ss](screenshots/screenshot22.PNG)
![ss](screenshots/screenshot21.PNG)

### 8. `git log --oneline --graph` в ветке `mybranch`
```
git log --oneline --graph
```
![ss](screenshots/screenshot23.PNG)

### 9-10. `git log --oneline --graph` в ветке `main`.
```
git switch main
```
Возвращаюсь на ветку `main` и просматриваю журнал

![ss](screenshots/screenshot24.PNG)

### 11. Новый файл с именем `file2.txt` и коммит
```
touch file2.txt
```
```
git add file2.txt
```
```
git commit -m "files"
```
![ss](screenshots/screenshot25.PNG)

В ветке `main` создан, добавлен в индекс и закоммичен файл `file2.txt`.

### 12. `git log --oneline --graph --all`
```
git log --oneline --graph --all
```
![ss](screenshots/screenshot26.PNG)

### 13-14. Пропал ли `file2.txt` в ветке `mybranch`
```
git switch mybranch
```
```
ls
```
После смены ветки 'file2.txt' остался в ветке `mybranch'

![ss](screenshots/screenshot27.PNG)

### 15. Разница между ветками
```
git diff mybranch main
```
![ss](screenshots/screenshot28.PNG)

Показаны различия между ветками `mybranch` и `main`

### 16. Скриншоты в ветке, ее коммит и пуш
Для заполнения `README.md` я заранее создал папку [`screenshots`](screenshots) и добавлял скриншоты по ходу работы. Отправляю оставшиеся на гитхаб

```
git add screenshots/ README.md
```

```
git commit -m "README.md_update"
```

```
git push -u origin mybranch
```

![ss](screenshots/screenshot29.PNG)

### 17. Проверка работы
```
git push -u origin main
```

![ss](screenshots/screenshot30.PNG)

Как это выглядит на сайте:

![ss](screenshots/screenshot31.PNG)

На странице репозитория на GitHub видны обе ветки (`main` и `mybranch`) и загруженные файлы.
