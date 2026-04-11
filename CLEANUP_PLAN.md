# 🧹 Plano de Limpeza do Projeto

## 📊 Problemas Identificados

### 🔴 Críticos
1. **Código duplicado**: `src/` vs `multi-injector/dll/` (duas DLLs diferentes)
2. **MinHook duplicado**: `deps/minhook` vs `multi-injector/deps/minhook`
3. **Projetos desconectados**: CMakeLists na raiz vs multi-injector

### 🟡 Médios
4. **JVM SDK não inicializado**: Código morto em `src/sdk/`
5. **Utilitários órfãos**: `Memory.h`, `Minecraft.h` não usados
6. **ModuleManager vazio**: Todos os módulos comentados
7. **Sem .gitignore na raiz**: Artefatos podem estar no git

## 🎯 Estratégia de Consolidação

### Opção 1: Multi-Injector como Principal (Recomendado)
- ✅ **Funcional**: Já compila e funciona
- ✅ **Completo**: Tem injector + DLL + detecção
- ✅ **Testado**: Já injetou com sucesso no Lunar Client

### Opção 2: Manter Ambos Separados
- ❌ **Confuso**: Dois projetos fazendo a mesma coisa
- ❌ **Duplicação**: MinHook em dois lugares
- ❌ **Manutenção**: Duas bases de código

## 🚀 Plano de Ação

### Fase 1: Consolidação
1. **Mover multi-injector para raiz**
2. **Remover src/ antigo**
3. **Unificar deps/minhook**
4. **Criar .gitignore na raiz**

### Fase 2: Limpeza
5. **Remover código morto**
6. **Consolidar utilitários**
7. **Atualizar documentação**

### Fase 3: Organização
8. **Estrutura final limpa**
9. **Build unificado**
10. **Testes finais**