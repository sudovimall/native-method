use jni::JNIEnv;
use jni::objects::JValue;
use jni::objects::{JClass, JObject};
use jni::sys::jobject;

#[warn(nonstandard_style)]
#[unsafe(no_mangle)]
pub extern "system" fn Java_com_sudorm_PS_create(mut env: JNIEnv, _class: JClass) -> jobject {
    let photo_class = match env.find_class("com/sudorm/Photo") {
        Ok(class) => class,
        Err(_) => return std::ptr::null_mut(),
    };

    let photo_obj = match env.new_object(&photo_class, "()V", &[]) {
        Ok(obj) => obj,
        Err(_) => return std::ptr::null_mut(),
    };

    // 就不管
    env.call_method(&photo_obj, "setWidth", "(I)V", &[JValue::Int(1920)])
        .unwrap();

    env.call_method(&photo_obj, "setHeight", "(I)V", &[JValue::Int(1080)])
        .unwrap();

    if let Ok(id_string) = env.new_string("1") {
        env.call_method(
            &photo_obj,
            "setId",
            "(Ljava/lang/String;)V",
            &[JValue::Object(&id_string)],
        )
        .unwrap();
    }

    photo_obj.into_raw()
}

#[warn(nonstandard_style)]
#[unsafe(no_mangle)]
pub extern "system" fn Java_com_sudorm_PS_fix(
    mut env: JNIEnv,
    _class: JClass,
    obj: JObject,
) -> jobject {
    if obj.is_null() {
        if let Ok(npe_class) = env.find_class("java/lang/NullPointerException") {
            let _ = env.throw_new(npe_class, "Input object is null");
        }
        return std::ptr::null_mut();
    }

    env.call_method(&obj, "setWidth", "(I)V", &[JValue::Int(1024)])
        .unwrap();

    env.call_method(&obj, "setHeight", "(I)V", &[JValue::Int(768)])
        .unwrap();

    obj.into_raw()
}
