import cv2

video = cv2.VideoCapture("C:/Users/Franek/Documents/aaaa/studia/inzynierka/tasmy/tasma7.mp4")

count = 0
line_x = 900

max_distance = 80
max_missing_frames = 15
tracked_objects = {}
next_object_id = 1

while True:
    ret, frame = video.read()
    if not ret: break

    grayscale = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
    blur = cv2.GaussianBlur(grayscale, (5, 5), 0)
    _, threshold = cv2.threshold( blur, 30, 255, cv2.THRESH_BINARY)
    
    morph = cv2.getStructuringElement( cv2.MORPH_RECT, (5,5))
    threshold = cv2.morphologyEx( threshold, cv2.MORPH_CLOSE, morph)

    contours, _ = cv2.findContours( threshold, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
    
    cv2.line( frame, (line_x, 0), (line_x, frame.shape[0]), (0,255,0), 2)
    used_ids = set()

    for contour in contours:

        blob_area = cv2.contourArea(contour)
        if blob_area < 1000: continue

        x, y, w, h = cv2.boundingRect(contour)

        cv2.rectangle( frame, (x,y), (x+w,y+h), (0,0,255), 2)

        centroid_x = x + w // 2
        centroid_y = y + h // 2
        cv2.circle( frame, (centroid_x, centroid_y), 5, (255,0,0), -1)

        matched_id = None
        min_distance = float("inf")

        for object_id, obj in tracked_objects.items():

            if object_id in used_ids: continue

            previous_x, previous_y = obj["centroid"]

            distance = ( (centroid_x - previous_x) ** 2 + (centroid_y - previous_y) ** 2) ** 0.5

            if ( distance < min_distance and distance < max_distance):
                min_distance = distance
                matched_id = object_id

        if matched_id is not None:
            previous_x, previous_y = tracked_objects[matched_id]["centroid"]

            if ( previous_x > line_x and centroid_x <= line_x and not tracked_objects[matched_id]["counted"]):
                count += 1
                tracked_objects[matched_id]["counted"] = True

            tracked_objects[matched_id]["centroid"] = ( centroid_x, centroid_y)

            tracked_objects[matched_id]["missing_frames"] = 0
            used_ids.add(matched_id)
        else:
            tracked_objects[next_object_id] = {
                "centroid": (centroid_x, centroid_y),
                "counted": False,
                "missing_frames": 0
            }
            matched_id = next_object_id
            used_ids.add(matched_id)
            next_object_id += 1

        cv2.putText( frame, f"ID {matched_id}", (x, y - 10), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255,255,255), 1)

    objects_to_delete = []
    for object_id in tracked_objects:

        if object_id not in used_ids:
            tracked_objects[object_id]["missing_frames"] += 1

            if ( tracked_objects[object_id]["missing_frames"] > max_missing_frames):
                objects_to_delete.append(object_id)

    for object_id in objects_to_delete:
        del tracked_objects[object_id]

    cv2.putText( frame, f"Count: {count}", (50,50), cv2.FONT_HERSHEY_SIMPLEX, 1, (0,255,0), 2 )
    cv2.imshow("Frame", frame)
    cv2.imshow("Threshold", threshold)

    key = cv2.waitKey(30)
    if key == 27: break

video.release()
cv2.destroyAllWindows()