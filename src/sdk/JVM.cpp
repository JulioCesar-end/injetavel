#include "JVM.h"
#include "../utils/Logger.h"

typedef jint(JNICALL* JNI_GetCreatedJavaVMs_t)(JavaVM**, jsize, jsize*);

bool JVM::Init() {
    HMODULE jvmDll = GetModuleHandleA("jvm.dll");
    if (!jvmDll) {
        Logger::Log("[JVM] jvm.dll not found.");
        return false;
    }

    auto fnGetVMs = reinterpret_cast<JNI_GetCreatedJavaVMs_t>(
        GetProcAddress(jvmDll, "JNI_GetCreatedJavaVMs")
    );
    if (!fnGetVMs) {
        Logger::Log("[JVM] JNI_GetCreatedJavaVMs not found.");
        return false;
    }

    jsize count = 0;
    fnGetVMs(&m_JVM, 1, &count);
    if (count == 0 || !m_JVM) {
        Logger::Log("[JVM] No JVM found.");
        return false;
    }

    m_JVM->AttachCurrentThread(reinterpret_cast<void**>(&m_Env), nullptr);
    Logger::Log("[JVM] Attached successfully.");
    return true;
}

jclass JVM::FindClass(const std::string& name) {
    if (!m_Env) return nullptr;
    return m_Env->FindClass(name.c_str());
}

jobject JVM::GetStaticObject(jclass clazz, const std::string& field, const std::string& sig) {
    if (!m_Env || !clazz) return nullptr;
    jfieldID fid = m_Env->GetStaticFieldID(clazz, field.c_str(), sig.c_str());
    if (!fid) return nullptr;
    return m_Env->GetStaticObjectField(clazz, fid);
}

jobject JVM::CallObjectMethod(jobject obj, const std::string& method, const std::string& sig) {
    if (!m_Env || !obj) return nullptr;
    jclass clazz = m_Env->GetObjectClass(obj);
    jmethodID mid = m_Env->GetMethodID(clazz, method.c_str(), sig.c_str());
    if (!mid) return nullptr;
    return m_Env->CallObjectMethod(obj, mid);
}

jobject JVM::GetObjectField(jobject obj, jclass clazz, const std::string& field, const std::string& sig) {
    if (!m_Env || !obj || !clazz) return nullptr;
    jfieldID fid = m_Env->GetFieldID(clazz, field.c_str(), sig.c_str());
    if (!fid) return nullptr;
    return m_Env->GetObjectField(obj, fid);
}

double JVM::GetDoubleField(jobject obj, jclass clazz, const std::string& field) {
    if (!m_Env || !obj || !clazz) return 0.0;
    jfieldID fid = m_Env->GetFieldID(clazz, field.c_str(), "D");
    if (!fid) return 0.0;
    return m_Env->GetDoubleField(obj, fid);
}

float JVM::GetFloatField(jobject obj, jclass clazz, const std::string& field) {
    if (!m_Env || !obj || !clazz) return 0.f;
    jfieldID fid = m_Env->GetFieldID(clazz, field.c_str(), "F");
    if (!fid) return 0.f;
    return m_Env->GetFloatField(obj, fid);
}

bool JVM::GetBoolField(jobject obj, jclass clazz, const std::string& field) {
    if (!m_Env || !obj || !clazz) return false;
    jfieldID fid = m_Env->GetFieldID(clazz, field.c_str(), "Z");
    if (!fid) return false;
    return m_Env->GetBooleanField(obj, fid);
}

int JVM::GetIntField(jobject obj, jclass clazz, const std::string& field) {
    if (!m_Env || !obj || !clazz) return 0;
    jfieldID fid = m_Env->GetFieldID(clazz, field.c_str(), "I");
    if (!fid) return 0;
    return m_Env->GetIntField(obj, fid);
}
