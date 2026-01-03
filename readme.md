# native方法
- 通过JNI或JNA的方式调用
- FFI(预览 JEP454)实现
# JDK
```java
    @IntrinsicCandidate
    public static native long currentTimeMillis();
```
# 作用
- 访问系统资源
- 对于计算密集型任务性能的提升

## 创建一个native方法
```java
public static native Object getNativeMethod();
```
## Java
```java
class Demo {
    static {
        System.loadLibrary("lib");
    }
}
```
## 生成头文件
- jdk8以后
```shell
javac -h . Demo.java
```
## 创建C文件
- 编译 
```shell
gcc -shared -fPIC -I"." -o libN.so PS.c 
要以lib为前缀 后缀根据系统
```
## 添加java.library
```shell
-Djava.library.path=/path/to/lib
```