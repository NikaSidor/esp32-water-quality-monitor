# 📤 Инструкция по загрузке в GitHub

## ✅ Шаг 1: Создайте репозиторий на GitHub

1. Перейдите на [GitHub.com](https://github.com) и войдите в свой аккаунт
2. Нажмите кнопку **"+"** в правом верхнем углу → **"New repository"**
3. Заполните форму:
   - **Repository name**: `esp32-water-quality-monitor`
   - **Description**: `ESP32 Water Quality Monitor - WQM-359 8-in-1 с WiFi и MQTT`
   - **Visibility**: Public (или Private, на ваше усмотрение)
   - **НЕ** создавайте README, .gitignore или лицензию (они уже есть)
4. Нажмите **"Create repository"**

## ✅ Шаг 2: Подключите локальный репозиторий к GitHub

После создания репозитория GitHub покажет инструкции. Выполните следующие команды:

```bash
# Перейдите в папку проекта
cd E:\cursor\esp32-water-quality-monitor

# Добавьте удаленный репозиторий (замените YOUR_USERNAME на ваш GitHub username)
git remote add origin https://github.com/YOUR_USERNAME/esp32-water-quality-monitor.git

# Переименуйте ветку в main (если нужно)
git branch -M main

# Загрузите код на GitHub
git push -u origin main
```

## 🔐 Если потребуется аутентификация

### Вариант 1: Personal Access Token (рекомендуется)

1. GitHub → Settings → Developer settings → Personal access tokens → Tokens (classic)
2. Generate new token (classic)
3. Выберите права: `repo` (полный доступ к репозиториям)
4. Скопируйте токен
5. При запросе пароля используйте токен вместо пароля

### Вариант 2: GitHub CLI

```bash
# Установите GitHub CLI (если еще не установлен)
# Затем:
gh auth login
gh repo create esp32-water-quality-monitor --public --source=. --remote=origin --push
```

## 📋 Быстрая команда (если у вас уже настроен GitHub CLI)

```bash
cd E:\cursor\esp32-water-quality-monitor
gh repo create esp32-water-quality-monitor --public --source=. --remote=origin --push
```

## ✅ Шаг 3: Проверьте результат

После успешной загрузки:
1. Откройте ваш репозиторий на GitHub
2. Убедитесь, что все файлы загружены
3. Проверьте, что README.md отображается правильно

## 📝 Дополнительные команды Git

### Просмотр статуса
```bash
git status
```

### Просмотр истории коммитов
```bash
git log --oneline
```

### Добавление изменений в будущем
```bash
git add .
git commit -m "Описание изменений"
git push
```

### Просмотр удаленного репозитория
```bash
git remote -v
```

## 🎯 Рекомендации

1. **Добавьте описание репозитория** на странице GitHub
2. **Добавьте теги** (tags) для версий: `v1.0.0`
3. **Создайте Release** на GitHub с описанием версии
4. **Добавьте topics** на GitHub: `esp32`, `mqtt`, `water-quality`, `iot`, `arduino`

## 🔗 Полезные ссылки

- [GitHub Docs](https://docs.github.com/)
- [Git Handbook](https://guides.github.com/introduction/git-handbook/)
- [GitHub CLI](https://cli.github.com/)

---

**Готово!** Ваш проект теперь на GitHub! 🎉

