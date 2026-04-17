# Importing library
import numpy as np




# Function to apply a 2D convolution filter from scratch
def apply_filter(image, kernel):



    # getting the dimensions of the image and kernel
    img_h, img_w = image.shape

    kernel_h, kernel_w = kernel.shape



    #zero-padding of size 1
    padded_img = np.zeros((img_h + 2, img_w + 2))

    padded_img[1:img_h+1, 1:img_w+1] = image



    # Making an empty array for the output
    output = np.zeros_like(image)



    # sliding window
    for y in range(img_h):

        for x in range(img_w):

            # region of interest
            region = padded_img[y:y+kernel_h, x:x+kernel_w]


            # multiplication and sum
            conv_value = np.sum(region * kernel)



            # Assigning the value to the output
            output[y, x] = conv_value



    # clipping the values to remain within 0-255 mathematically
    output = np.clip(output, 0, 255)



    # casting back to integers and returning
    return output.astype(int)


