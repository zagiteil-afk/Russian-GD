<img src="logo.png" alt="ГД" width="96" align="right">

# Russian GD

Русификатор Geometry Dash от **VeurGMD**. Переводит меню, диалоги, достижения, редактор уровней и подсказки к триггерам. Русские текстуры и кириллические шрифты входят в мод.

**Geometry Dash 2.2091** · **Geode 6.1.0** · Windows x64 и Android ARMv7 / ARM64

| Поиск уровней | Настройки редактора |
| --- | --- |
| ![Поиск и фильтры на русском языке](screenshots/search.png) | ![Выбор цветов, режима и музыки](screenshots/editor-settings.png) |

## Установка

Установи [Geode](https://geode-sdk.org/) для своей версии игры. В разделе **Releases** нужен файл `rueditor.localization.geode`, а не архив исходников GitHub.

- **Windows x64:** закрой игру, помести файл в `Geometry Dash/geode/mods/` вместо предыдущей версии и запусти игру.
- **Android:** с версии 0.4.30 оба пакета содержат библиотеки для 32- и 64-битной игры. Импортируй один файл `.geode` в Geode без распаковки и перезапусти игру. Если раньше появлялась ошибка `android32.so`, замени старую версию, не оставляя два экземпляра мода.

Не подключай одновременно старый GD Rus Pack в Texture Loader: он перекрывает текстуры мода. Если установлен отдельный `rueditor.localization-fixes`, убери его из папки `mods`. Настройки и личный словарь удалять не нужно.

## Настройка

Кнопка **RU** слева от ползунка музыки в настройках игры переключает язык. В Geode открой настройки **Russian GD**, чтобы отдельно выбрать язык редактора, текстуры, логотип, названия официальных уровней и маппаков. При редактировании уровня смена текстур откладывается до выхода в главное меню.

В `geode/config/rueditor.localization/extra-ru.tsv` можно добавить свой перевод: исходная фраза, табуляция, перевод. Сохрани файл в UTF-8 и перезапусти игру. Необязательный журнал неизвестных подписей редактора — `missing-ru.txt` в той же папке.

## Перевод по запросу и приватность

Основной интерфейс и встроенный словарь работают локально. Кнопка **RU** рядом с уровнем, списком, треком или комментарием показывает перевод. Если его нет в словаре, мод отправляет запрошенный текст в [MyMemory](https://mymemory.translated.net/). Идентификаторы уровня и комментария и имя автора отдельно не передаются. Не отправляй конфиденциальный текст.

Онлайн-перевод справки по кнопке **i** включается отдельно и по умолчанию выключен. Для неизвестной подсказки сервис получает до 500 байт. При недоступности сервиса остаётся оригинал. Ссылки в комнате автора открываются во внешнем браузере.

## Сборка

Для Windows нужны [Geode SDK](https://docs.geode-sdk.org/getting-started/) 6.1.0, Geode CLI 4.0.2, Visual Studio с C++ x64 и clang-cl, CMake 3.29+, Ninja, Python 3.9+ и Android NDK r29. Задай `GEODE_SDK` и `ANDROID_NDK_ROOT`, затем в корне проекта выполни:

```bat
build.cmd
```

Скрипт не устанавливает мод. Обе платформы собираются из `src/` и `resources/` без внешнего ядра RuEditor.

| Файл | Назначение |
| --- | --- |
| `dist/rueditor.localization.geode` | Windows x64 + Android ARMv7 / ARM64, универсальный файл для Geode Index |
| `dist/Android/rueditor.localization.geode` | Импорт на Android ARMv7 / ARM64 без библиотеки Windows |

В GitHub Actions запусти **Build Russian GD**. Архив **Russian-GD** содержит те же два пакета со ссылками на исходники и Issues текущего репозитория. Workflow не публикует релизы и не отправляет мод на модерацию. Для [подачи в Geode](https://docs.geode-sdk.org/mods/publishing/) приложи универсальный `.geode` к релизу и укажи прямую ссылку на него. Тег релиза должен совпадать с `version` из `mod.json`. Уже опубликованный файл не заменяй: для обновления создай новую версию.

## Авторы и материалы

- **VeurGMD** — Russian GD. [Канал автора](https://t.me/VeurGMD).
- В основе — Russian Level Editor и словари RuEditor. При разработке использовались инструменты ИИ.
- [Nunito](resources/Nunito-OFL.txt) — The Nunito Project Authors, SIL OFL 1.1. [Pusab](resources/Pusab-COPYRIGHT.txt) — Ryoichi Tsunekawa. Мод использует готовые растровые шрифты.
- Музыка в комнате автора: [Local Forecast - Elevator](https://incompetech.com/music/royalty-free/index.html?isrc=USUAN1300012) — Kevin MacLeod (incompetech.com). Music promoted by [Chosic](https://www.chosic.com/download-audio/29282/). [Creative Commons Attribution 3.0](https://creativecommons.org/licenses/by/3.0/).

Неофициальный проект, не связанный с RobTop Games. Права на сторонние материалы принадлежат их владельцам.
