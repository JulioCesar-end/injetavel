# 🎯 Multi-Client Minecraft Injector

Injetor universal para clientes Minecraft com detecção automática e hooks OpenGL.

## ✨ Características

- 🔍 **Detecção automática** de clientes Minecraft
- 🎯 **Suporte completo** ao Lunar Client
- 🚀 **Injeção em x64** (64-bit)
- 📊 **Logging detalhado** com debug
- 🔧 **Hooks OpenGL** para renderização

## 🎮 Clientes Suportados

- ✅ **Lunar Client** (todas as variações)
- ✅ **Badlion Client**
- ✅ **Feather Client**
- ✅ **Vanilla Minecraft** (Java)
- ✅ **Minecraft Windows 10**

## 🚀 Como Usar

### Compilar
```bash
build.bat
```

### Testar Detecção
```bash
cd build/Release
test_detection.bat
```

### Injetar (Como Administrador)
```bash
cd build/Release
# Clique direito em injector.exe → Executar como Administrador
injector.exe
```

## 📁 Estrutura

```
├── src/           # Código do injetor
├── dll/           # DLL a ser injetada
├── deps/          # Dependências (MinHook)
├── build/         # Arquivos compilados
└── build.bat      # Script de compilação
```

## 🔧 Requisitos

- Visual Studio 2019+ ou Build Tools
- CMake 3.20+
- Windows 10/11 x64

## 📊 Resultado Esperado

```
=================================
  Multi-Client MC Injector
=================================

[+] Found 1 client(s):
    - Lunar Client (PID: 12345)

[*] Injecting into Lunar Client...
[+] Success!

[*] Injected into 1/1 clients.
```

## 🐛 Troubleshooting

### "No Minecraft clients found"
- Certifique-se de que o cliente está aberto
- Execute como Administrador
- Verifique `injector.log`

### "Access denied"
- Execute como Administrador

### "DLL not found"
- Certifique-se de que `client.dll` está na mesma pasta

## 📝 Logs

Todos os logs são salvos em `injector.log` na pasta do executável.

---

**Compilado e testado com sucesso** ✅