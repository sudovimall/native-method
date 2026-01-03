package com.sudorm;

public class Main {

    static {
        System.loadLibrary("PS");
    }

    static void main() {
        Photo photo = PS.create();
        System.out.println(photo);

        photo = PS.fix(photo);
        System.out.println(photo);
    }
}
