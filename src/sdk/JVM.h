#pragma once
#include <Windows.h>
#include <jni.h>
#include <string>

class JVM {
public:
    static JVM& Get() {
        static JVM instance;
        return instance;
    }

    bool Init();

    JNIEnv* GetEnv()  const { return m_Env; }
    JavaVM* GetJVM()  const { return m_JVM; }

    // Find a loaded class by name (e.g. "net/minecraft/client/Minecraft")
    jclass FindClass(const std::string& name);

    // Get a static object field value
    jobject GetStaticObject(jclass clazz, const std::string& field, const std::string& sig);

    // Call a method that returns an object
    jobject CallObjectMethod(jobject obj, const std::string& method, const std::string& sig);

    // Get a field value (object)
    jobject GetObjectField(jobject obj, jclass clazz, const std::string& field, const std::string& sig);

    // Get a double field
    double GetDoubleField(jobject obj, jclass clazz, const std::string& field);

    // Get a float field
    float GetFloatField(jobject obj, jclass clazz, const std::string& field);

    // Get a boolean field
    bool GetBoolField(jobject obj, jclass clazz, const std::string& field);

    // Get an int field
    int GetIntField(jobject obj, jclass clazz, const std::string& field);

private:
    JVM() = default;

    JavaVM* m_JVM = nullptr;
    JNIEnv* m_Env = nullptr;
};
