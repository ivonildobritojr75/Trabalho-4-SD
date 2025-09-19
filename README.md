Requisitos no Windows
1. Docker Desktop
2. Docker Compose

Passo a passo:

1. Abra o PowerShell e o Docker Desktop.
2. Navegue até a pasta do projeto.
3. Permita execução temporária de scripts:
   Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass
4. Baixe dependências e suba containers:
   - fetch_third_party.ps1
   - docker compose build
   - docker compose up -d
5. Verifique containers:
   docker ps
   Aparece master, slave_letras e slave_numeros rodando.
6. Teste com PowerShell (No outro computador):
   - Crie `teste.txt` com `abc123` dentro.
   - Execute:
     Invoke-WebRequest -Uri "http://0.0.0.0:8000/process" -Method POST -InFile "teste.txt" -ContentType "text/plain"

Exemplos:
<img width="1920" height="962" alt="image" src="https://github.com/user-attachments/assets/084adb5c-7cbe-4f1b-9873-421abe3c46ed" />
<img width="1907" height="493" alt="image" src="https://github.com/user-attachments/assets/099ce643-b5bc-495b-8890-10a88c52ac4a" />
