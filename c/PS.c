#include "stdlib.h"
#include "com_sudorm_PS.h"
#include "jni.h"
#include "jni_md.h"

JNIEXPORT jobject JNICALL Java_com_sudorm_PS_create
(JNIEnv *env, jclass clazz) {
    jclass photoClass = (*env)->FindClass(env, "com/sudorm/Photo");
    if (photoClass == NULL) {
        return NULL;
    }

    jmethodID constructor = (*env)->GetMethodID(env, photoClass, "<init>", "()V");
    if (constructor == NULL) {
        return NULL;
    }

    jobject photoObj = (*env)->NewObject(env, photoClass, constructor);

    jmethodID set_width = (*env)->GetMethodID(env, photoClass, "setWidth", "(I)V");
    if (set_width != NULL) {
        (*env)->CallVoidMethod(env, photoObj, set_width, 1920);
    }
    jmethodID set_height = (*env)->GetMethodID(env, photoClass, "setHeight", "(I)V");
    if (set_height != NULL) {
        (*env)->CallVoidMethod(env, photoObj, set_height, 1080);
    }
    jmethodID set_id = (*env)->GetMethodID(env, photoClass, "setId", "(Ljava/lang/String;)V");
    if (set_id != NULL) {
        (*env) ->CallVoidMethod(env, photoObj, set_id, (*env)->NewStringUTF(env, "1"));
    }

    return photoObj;
}

JNIEXPORT jobject JNICALL Java_com_sudorm_PS_fix
(JNIEnv *env, jclass clazz, jobject obj) {
    if (obj == NULL) {
        (*env)->ThrowNew(env, (*env)->FindClass(env, "java/lang/NullPointerException"), "Input object is null");
        return NULL;
    }

    jclass photoClass = (*env)->GetObjectClass(env, obj);
    if (photoClass == NULL) {
        return NULL;
    }

    jmethodID setWidthMethod = (*env)->GetMethodID(env, photoClass, "setWidth", "(I)V");
    jmethodID setHeightMethod = (*env)->GetMethodID(env, photoClass, "setHeight", "(I)V");

    if (setWidthMethod != NULL) {
        (*env)->CallVoidMethod(env, obj, setWidthMethod, 1024);
    }

    if (setHeightMethod != NULL) {
        (*env)->CallVoidMethod(env, obj, setHeightMethod, 768);
    }

    return obj;
}
