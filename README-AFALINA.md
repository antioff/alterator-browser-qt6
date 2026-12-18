# alterator-browser-qt6 для AfLinux: gear-репозиторий с патчем AFALINA

Клон gear-репозитория ALT `https://git.altlinux.org/gears/a/alterator-browser-qt6.git`.
Ветка **`afalina`** = тег ALT `3.7.17-alt1` (ветка p11) + один наш коммит:

- `alterator-browser-qt6-no-popup-animation.patch` (Patch0 в spec, правило
  `copy:` в `.gear-rules`): выключает анимацию всплывающих диалогов;
- `Release: alt1.afalina1` и запись в `%changelog`;
- этот файл.

Ветки ALT (`p11`) не трогаем, все правки только в `afalina`.

## Зачем патч

С версии 3.7.8 всплывающие диалоги (например, «Запланированные операции» на
шаге разметки диска) встраиваются в главное окно и выезжают снизу с
проявлением из прозрачности (QPropertyAnimation + QGraphicsOpacityEffect,
`Browser::popupAdd` в browser.cc). В VirtualBox в режиме BIOS (2026-12-16)
экран переставал обновляться посреди анимации: диалог оставался
полупрозрачным, кнопки OK/Отмена ниже видимой области, установщик казался
зависшим. Патч показывает диалог сразу; вернуть поведение ALT:
`ALTERATOR_POPUP_ANIMATION=1`.

Release выше `alt1`, поэтому при сборке образа apt выбирает наш пакет
вместо пакета из ветки.

## Сборка и выкладка

```bash
cd ~/claude-desktop/git/RPM/alterator-browser-qt6
git checkout afalina
~/claude-desktop/git/RPM/build-gear.sh alterator-browser-qt6
```

rpm попадает в `~/claude-desktop/repo/x86_64/RPMS.aflinux`, src.rpm в
`~/claude-desktop/repo/srpm`. Вручную:

```bash
gear --hasher -- hsh --apt-config=$HOME/apt/apt.conf.p11.x86_64 --no-sisyphus-check ~/hasher_p11
cp ~/hasher_p11/repo/x86_64/RPMS.hasher/alterator-browser-qt6-*afalina*.rpm ~/claude-desktop/repo/x86_64/RPMS.aflinux/
cp ~/hasher_p11/repo/SRPMS.hasher/alterator-browser-qt6-*afalina*.src.rpm ~/claude-desktop/repo/srpm/
genbasedir --bloat --topdir=$HOME/claude-desktop/repo x86_64 aflinux
```

## Обновление на новую версию ALT

### Скриптом

```bash
cd ~/claude-desktop/git/RPM/alterator-browser-qt6
./update-sources.sh          # до версии из p11, если она новее нашей базы
./update-sources.sh -s       # до новейшего тега ветки sisyphus
./update-sources.sh -t ТЕГ   # до указанного тега ALT
./update-sources.sh -s -c    # то же + сборка и выкладка (build-gear.sh)
```

Скрипт (`update-sources.sh` вызывает общий `../update-alt-fork.sh`):
забирает теги ALT, вливает новый тег в ветку `afalina` (`git merge`,
история сохраняется), собирает spec трёхсторонним слиянием (Version,
Release и changelog из ALT, наши вставки сохраняются), ставит Release
`<релиз ALT>.afalina1`, пишет changelog с текстом нашей правки, коммитит и
ставит тег. Если версия не новее: `already up to date` (и пишет, что есть в
sisyphus). При конфликте вне spec ничего не меняет и просит сделать
вручную; при конфликте в spec оставляет слияние незавершённым с метками
конфликта в spec.

После обновления проверить сборку (ложится ли наша правка на новый код):
`~/claude-desktop/git/RPM/build-gear.sh alterator-browser-qt6`; не собралось: поправить,
`git commit`, `gear-create-tag -f`.

### Вручную

1. Забрать новые теги ALT и посмотреть, что вышло в p11:
   ```bash
   cd ~/claude-desktop/git/RPM/alterator-browser-qt6
   git fetch origin --tags
   git log --oneline origin/p11 -5
   ```
2. Перенести наш коммит на новый тег ALT (например 3.7.18-alt1):
   ```bash
   git checkout afalina
   git rebase --onto 3.7.18-alt1 3.7.17-alt1 afalina
   ```
   Конфликт будет в spec (Version/Release/changelog): взять spec ALT и
   заново добавить наши строки: Release `alt1.afalina1`, Patch0 с
   комментарием, `%patch0 -p1` после `%setup`, запись changelog.
3. Проверить, что патч ложится на новый browser.cc (пробная сборка
   незакоммиченного состояния):
   ```bash
   gear --commit --hasher -- hsh --apt-config=$HOME/apt/apt.conf.p11.x86_64 --no-sisyphus-check ~/hasher_p11
   ```
   Не лёг: поправить патч (правка в копии исходников из
   `alterator-browser-qt/`, затем `diff -u`), сохранить в тот же файл.
   Если в ALT анимацию исправили сами, патч и эту ветку можно убрать и
   брать пакет из ветки.
4. Запись в changelog, коммит, тег:
   ```bash
   add_changelog -e "- rebuild with AFALINA popup animation patch" alterator-browser-qt.spec
   git add -A
   gear-commit
   gear-create-tag        # тег <Version>-<Release>, например 3.7.18-alt1.afalina1
   ```
5. `~/claude-desktop/git/RPM/build-gear.sh alterator-browser-qt6`
6. В образ пакет попадёт при следующей пересборке ISO (только по команде Антона).

Правка только нашего патча при той же версии ALT: Release
`alt1.afalina1` → `alt1.afalina2`, add_changelog, коммит, gear-create-tag,
сборка. Ошибочный тег: `git tag -d <тег>`, исправить, `gear-create-tag -f`.

## Важно

- Начало spec ALT только ASCII (rpmbuild ALT не принимает spec с не-ASCII в
  первых сотнях байт), поэтому наши русские комментарии стоят ниже.
- В комментариях spec не писать знак процента.

## Зеркало на GitHub

Репозиторий https://github.com/antioff/alterator-browser-qt6 (публичный: форк gear ALT под GPL),
remote `github`. Пушатся все ветки (`afalina` и `sisyphus`) и все теги, включая теги ALT.
Пуш веток и тегов идёт сам в конце каждой
`~/claude-desktop/git/RPM/build-gear.sh alterator-browser-qt6` (и `./update-sources.sh -c`).
После коммита или тега без сборки запушить руками:

```bash
~/claude-desktop/git/RPM/push-github.sh alterator-browser-qt6
```
